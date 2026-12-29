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
    .forEach(({ name, sources, actions }) => {
      plugins.push({
        name,
        sources: sources.map(({ category, items, properties }) => ({
          name: `${category}/${items[0]}`,
          propertyNames: Object.keys(properties),
        })),
        actions: actions.map(({ name, parameters }) => ({
          name,
          // This structure seems to vary a lot
          parameterNames: parameters && parameters.properties && Object.keys(parameters.properties).length
            ? Object.keys(parameters.properties)
            : [],
        })),
      });
    });

  return plugins;
};

const sendNextSourceAction = (plugin, index, type) => {
  const list = type === SourceActionType.SOURCE ? plugin.sources : plugin.actions;
  if (index >= list.length) return;

  const item = list[index];
  const propArr = type === SourceActionType.SOURCE ? item.propertyNames : item.parameterNames;
  const srcActTotal = plugin.sources.length + plugin.actions.length;
  Pebble.sendAppMessage({
    SRC_ACT_NAME: item.name,
    SRC_ACT_TYPE: type,
    SRC_ACT_DESCRIPTION: `${propArr.length} ${type === SourceActionType.SOURCE ? 'properties' : 'parameters'}`,
    SRC_ACT_TOTAL: srcActTotal,
  }, () => {
    console.log(`Sent src/action ${index}`);

    // Switch to actions if done here
    const nextIndex = index + 1;
    if (type === SourceActionType.SOURCE && nextIndex >= list.length) {
      sendNextSourceAction(plugin, 0, SourceActionType.ACTION);
      return;
    }

    // Carry on with sources
    sendNextSourceAction(plugin, nextIndex, type);
  });
};

/**
 * Send next plugin from the list
 */
const sendNextPlugin = (plugins, index) => {
  // All done!
  if (index >= plugins.length) return;

  const { name, sources, actions } = plugins[index];
  Pebble.sendAppMessage({
    PLUGIN_NAME: name,
    PLUGIN_DESCRIPTION: `${sources.length} sources, ${actions.length} actions`,
    PLUGIN_TOTAL: plugins.length,
  }, () => {
    // Chain together like News Headlines
    sendNextPlugin(plugins, index + 1);
  }, (e) => {
    console.error(`Failed to send plugin data for ${name}`);
    console.log(e);
  });
};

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
});
