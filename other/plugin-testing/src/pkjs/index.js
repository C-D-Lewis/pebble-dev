const discoverPlugins = () => {
  Pebble
    .enumeratePlugins()
    .forEach((item) => {
      console.log(`=== ${item.name} =================================`);
      item.sources.forEach((p) => {
        console.log(`Source "${p.category}/${p.items}"`);
        Object.entries(p.properties).forEach(([k, v]) => {
          console.log(`  "${k}" [${v}]`);
        })
      });
      if (item.actions.length) {
        item.actions.forEach((p) => {
          console.log(`Action: ${p.name}`);
        });
      }
      console.log('');
    });
};

const testPlugin = (category, item) => {
  Pebble.subscribeToSource({
    category,
    item,
    onData: ({ instances }) => {
      console.log(`${category}/${item}`);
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

Pebble.addEventListener('ready', (e) => {
  discoverPlugins();

  // Uncomment to get data sample
  // testPlugin('phone', 'phone_state');
  // testPlugin('calendar', 'event');
  // testPlugin('watch', 'switch_setting');
  // testPlugin('watch', 'app');
  // testPlugin('music', 'track');
  testPlugin('weather', 'location');
});
