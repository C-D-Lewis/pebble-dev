/** DISABLE before release! */
const TEST_MODE = false;
/** Test data to send instead (emulator) */
const TEST_DATA = [
  {
    name: 'Phone',
    sources: [
      {
        name: 'phone/phone_state',
        propertyNames: ['battery_level', 'cell', 'wifi', 'mobile_data'],
      },
    ],
    actions: [],
  },
  {
    name: 'Calendar',
    sources: [
      {
        name: 'calendar/event',
        propertyNames: ['name', 'location', 'description', 'starts_at', 'ends_at', 'all_day', 'calendar'],
      },
    ],
    actions: [],
  },
];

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

  if (TEST_MODE) return TEST_DATA;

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
          parameterNames: parameters && parameters.properties && Object.keys(parameters.properties).length
            ? Object.keys(parameters.properties)
            : [],
        })),
      });
    });

  return plugins;
};

/**
 * Send next plugin from the list
 */
const sendNextPlugin = (plugins, index) => {
  // All done!
  if (index >= plugins.length) return;

  const { name, sources, actions } = plugins[index];

  Pebble.sendAppMessage({
    LOADING_TOTAL: plugins.length,
    PLUGIN_NAME: name,
    PLUGIN_DESCRIPTION: `${sources.length} sources, ${actions.length} actions`,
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
  console.log(JSON.stringify(plugins, null, 2));

  sendNextPlugin(plugins, 0);
});
