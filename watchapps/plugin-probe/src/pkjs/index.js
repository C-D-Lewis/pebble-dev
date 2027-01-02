/** Sourc/action type enum, match C side */
const SourceActionType = {
  SOURCE: 0,
  ACTION: 1,
};

/**
 * Build array of enough plugin data for this app.
 * Scope limited to sensible LoD (what is it and what is available)
 * {
 *   name
 *   sources[]
 *     name
 *     propertyNames[]
 *       name
 *   actions[]
 *     name
 *     parameterNames[]
 * }
 */
const buildPluginData = () => {
  const plugins = [];

  Pebble
    .enumeratePlugins()
    .forEach((p) => {
      // console.log(JSON.stringify(p, null, 2));

      const { name, sources, actions, uuid } = p;
      plugins.push({
        name,
        sources: sources.map(({ category, items, properties, callerPermissions }) => ({
          name: `${category}/${items[0]}`,
          propertyNames: Object.keys(properties),
          permissions: (callerPermissions || []).map(p => p.name),
          pluginUuid: uuid,
        })),
        actions: actions.map(({ name, parameters, callerPermissions }) => ({
          name,
          // This structure seems to vary a lot
          parameterNames: parameters && parameters.properties && Object.keys(parameters.properties).length
            ? Object.keys(parameters.properties)
            : [],
          permissions: (callerPermissions || []).map(p => p.name),
          pluginUuid: uuid,
        })),
      });
    });

  return plugins.sort((a, b) => a.name.localeCompare(b.name));
};

const sendNextSourceAction = (plugin, index, type) => {
  try {
    const list = type === SourceActionType.SOURCE ? plugin.sources : plugin.actions;
    // Out of sources, switch to actions
    if (type === SourceActionType.SOURCE && index >= list.length) {
      sendNextSourceAction(plugin, 0, SourceActionType.ACTION);
      return;
    }
    // Nothing left after actions
    if (type === SourceActionType.ACTION && index >= list.length) return;

    const item = list[index];
    const { name, propertyNames, parameterNames, permissions, pluginUuid } = item;
    const propArr = type === SourceActionType.SOURCE ? propertyNames : parameterNames;
    const srcActTotal = plugin.sources.length + plugin.actions.length;
    Pebble.sendAppMessage({
      SRC_ACT_NAME: name,
      SRC_ACT_TYPE: type,
      SRC_ACT_DESCRIPTION: `${propArr.length} ${type === SourceActionType.SOURCE ? 'properties' : 'parameters'}`,
      SRC_ACT_PERMISSIONS: permissions && permissions.length ? `Perms: ${permissions.join(', ')}` : '',
      SRC_ACT_PLUGIN_UUID: pluginUuid,
      SRC_ACT_TOTAL: srcActTotal,
    }, () => {
      // console.log(`Sent src/action ${index}`);
      sendNextSourceAction(plugin, index + 1, type);
    }, (e) => {
      console.log(e);
    });
  } catch (e) {
    console.log(e);
  }
};

/**
 * Send next plugin from the list
 */
const sendNextPlugin = (plugins, index) => {
  // All done!
  if (index >= plugins.length) return;

  const { name, sources, actions } = plugins[index];
  const bothTypes = sources.length > 0 && actions.length > 0;
  const description = '' + (sources.length > 0 ? `${sources.length} sources` : '')
    + `${bothTypes ? ', ' : ''}`
    + (actions.length > 0 ? `${actions.length} actions` : '');
  Pebble.sendAppMessage({
    PLUGIN_NAME: name,
    PLUGIN_DESCRIPTION: description,
    PLUGIN_TOTAL: plugins.length,
  }, () => {
    // Chain together like News Headlines
    sendNextPlugin(plugins, index + 1);
  }, (e) => {
    console.log(e);
  });
};

/**
 * Test a plugin's source to show data returned
 */
const testPluginSource = (name) => {
  const [category, item] = name.split('/');

  const handle = Pebble.subscribeToSource({
    category,
    item,
    onData: ({ pluginUuid, instances }) => {
      console.log(`${category}/${item} [${pluginUuid}]`);
      if (!instances.length) {
        // TODO: Feedback in UI
        console.log(' - No instances returned');
        return;
      }

      // Build string summary (assume for now one instance for labelling purposes)
      let summary = '';
      instances.forEach(({ properties }) => {
        Object.entries(properties).forEach(([k, v]) => {
          if (v.shortText && v.shortText.text) {
            summary += `  ${k}: ${v.shortText.text}\n`;
          } else {
            summary += `  ${k}: ${JSON.stringify(v)}\n`;
          }
        });
      });

      // Stop getting updates
      handle.unsubscribe();

      Pebble.sendAppMessage({
        TEST_RESULT_DATA: summary,
      }, (e) => {
        console.log(e);
      });
    },
  });
}

Pebble.addEventListener('ready', (e) => {
  const plugins = buildPluginData();
  // console.log(JSON.stringify(plugins, null, 2));

  // Send plugins for initial menu
  sendNextPlugin(plugins, 0);
});

Pebble.addEventListener('appmessage', (e) => {
  const { payload: dict } = e;
  console.log(`appmessage: ${JSON.stringify(dict)}`);

  // Request for the sources and actions
  if (typeof dict.LOAD_SRC_ACT !== 'undefined') {
    const index = dict.LOAD_SRC_ACT;
    const plugin = buildPluginData()[index];
    sendNextSourceAction(plugin, 0, SourceActionType.SOURCE);
  }

  // Request to test a source
  if (typeof dict.TEST_SRC_ACT_NAME !== 'undefined') {
    const name = dict.TEST_SRC_ACT_NAME;
    const type = typeof dict.TEST_SRC_ACT_PLUGIN_UUID !== 'undefined' ? SourceActionType.ACTION : SourceActionType.SOURCE;
    
    // Test action
    if (typeof dict.TEST_SRC_ACT_PLUGIN_UUID !== 'undefined') {
      testPluginAction(name, dict.TEST_SRC_ACT_PLUGIN_UUID);
      return;
    } 
    
    // Test source
    testPluginSource(name);
  }
});
