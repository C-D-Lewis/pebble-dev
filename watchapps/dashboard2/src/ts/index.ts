import { PhoneStateInstance } from "./types";

// Until PKTS is updated
const PebbleExt = Pebble as typeof Pebble & {
  subscribeToSource: (options: {
    category: string;
    item: string;
    onData: (data: {
      instances: {
        properties: Record<string, unknown>;
      }[];
    }) => void;
  }) => void;
};

/**
 * Subscribe to phone state plugin.
 */
const subscribePhoneState = () => {
  PebbleExt.subscribeToSource({
    category: 'phone',
    item: 'phone_state',
    onData: async ({ instances }) => {
      if (!instances || instances.length === 0) return;

      const {
        properties: {
          cell: {
            shortText: { text: cellState },
          },
        },
      } = instances[0] as PhoneStateInstance;
      const dict = {
        SYNC_CELL_STATE: cellState,
      };
      await PebbleTS.sendAppMessage(dict);
    },
  });
};

Pebble.addEventListener('ready', async (e) => {
  console.log('PebbleKit JS ready!');
  
  subscribePhoneState();
});
