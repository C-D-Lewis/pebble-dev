const discoverPlugins = () => {
  Pebble
    .enumeratePlugins()
    .forEach((item) => {
      console.log(`===== ${item.name} [${item.uuid}] =====`);
      item.sources.forEach((p) => {
        console.log(`Source "${p.category}/${p.items}" properties:`);
        Object.entries(p.properties).forEach(([k, v]) => {
          console.log(` - "${k}" [${v}]`);
        })
      });
      if (item.actions.length) {
        item.actions.forEach((p) => {
          console.log(`Action "${p.name}" parameters:`);
          // The structure here seems to vary a lot when there are none
          if (p.parameters && p.parameters.properties && Object.keys(p.parameters.properties).length) {
            Object.entries(p.parameters.properties).forEach(([k, v]) => {
              console.log(` - "${k}" [${v.type}]`);
            });
          } else {
            console.log('  None');
          }
        });
      }
      console.log('');
    });
};

const testPluginSource = (category, item) => {
  Pebble.subscribeToSource({
    category,
    item,
    onData: ({ pluginUuid, instances }) => {
      console.log(`${category}/${item} [${pluginUuid}]`);
      if (!instances.length) {
        console.log(' - No instances returned');
        return;
      }

      instances.forEach(({ instanceId, properties }) => {
        console.log(`id: ${instanceId}`);
        Object.entries(properties).forEach(([k, v]) => {
          if (v.shortText && v.shortText.text) {
            console.log(`  ${k}: ${v.shortText.text}`);
          } else {
            console.log(`  ${k}: ${JSON.stringify(v)}`);
          }
        });
        console.log('');
      });
    },
  });
};

const testPluginAction = (pluginUuid, actionName, args) => {
  Pebble
    .invokeAction({
      plugin: pluginUuid,
      action: actionName,
      args,
    })
    .then(console.log)
    .catch(console.log);
};

Pebble.addEventListener('ready', (e) => {
  discoverPlugins();

  // Uncomment to get data sample (including plugin UUIDs)
  testPluginSource('phone', 'phone_state');
  // testPluginSource('calendar', 'event');
  // testPluginSource('watch', 'switch_setting');
  // testPluginSource('watch', 'app');
  // testPluginSource('music', 'track');
  // testPluginSource('weather', 'location');
  // testPluginSource('muninn', 'stats');
  // testPluginSource('notifications', 'notification');  // Requires 'Notifications' permission

  // Uncomment to test actions
  // testPluginAction('00000000-0000-0000-0001-000000000008', 'ring');  // phone/find_my_phone
});
