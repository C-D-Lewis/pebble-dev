# muninn :zap: :bird:

<table>
  <tr>
    <td><img src="screenshots/emery.png" /></td>
    <td><img src="screenshots/emery-graph.png" /></td>
    <td><img src="screenshots/emery-stats.png" /></td>
  </tr>
</table>

_Odin tasked Muninn with memory of the land... Over time, he will provide you
with battery wisdom._

* [Description](#description)
* [Plugin](#plugin)
* [Backend](#backend)
* [Bugs](#bugs)

## Description

Muninn is an extremely lightweight battery tracking and prediction app. It uses the Wakeup API (every 6 hours) instead of the Background Worker to monitor trends and provide insight without negatively affecting battery life, using a moving average of readings over time to estimate days left, rate of discharge, next charge date, and more!

Note: the Settings page is used for web stats, available after a few days of samples have been collected.

Features:
- Negligible battery impact
- Days remaining and drain rate estimation
- Last observed charge and predicted next charge date
- Graph log of recent samples, up to 4 days
- Sync up to 120 days of data to the phone for long-term insights
- Upload and view all your data in web config page
- Set an AppGlance to show estimate in the launcher menu
- View general battery tips
- Pebble Plugin with useful battery stats (est. days remaining, battery life, discharge per day, etc.) on supported devices

Options:
- Custom low battery threshold notification (50%/20%/10%)
- Timeline pin at noon on the last day remaining
- High (above average) rate of drain notification
- One day left notification
- Auto-update of web config page stats (noon daily)

Important notes:
- If the watch is off at the next sample time, the app must be launched to allow wakeups to be resumed.
- The initial estimate may be an overestimate but will smooth out soon after.

## Plugin

Installing the Muninn watchapp will also make the Muninn
[Pebble Plugin](https://developer.repebble.com/guides/plugins/) `muninn/stats`
available for other watchapps and watchfaces to consume useful statistics about
the user's battery life, discharge rates, and more.

If the user does not yet have enough samples for these stats, no useful data
will be reported by the plugin and `-1` values will be returned.

Currently the exposed properties are as follows. All values are rounded for
simplicity and consistency. Prefer `dischargeRate` over `lastWeekRate` for best
consistency with watchapp.

| Name            | Type           | Description                                  |
|-----------------|----------------|----------------------------------------------|
| `daysRemaining` | `numericValue` | Estimated number of days remaining of charge |
| `batteryLife`   | `numericValue` | Estimated total battery life in days         |
| `dischargeRate` | `numericValue` | Current watchapp discharge rate              |
| `lastWeekRate`  | `numericValue` | Discharge rate from previous week only       |
| `chargePercent` | `numericValue` | Last observed battery level                  |
| `updatedAt`     | `numericValue` | Last time the stats were updated             |

To consume the plugin data, register a source handler:

> See the `muninn-watchface` directory for a complete example consuming
> watchface.

```js
Pebble.addEventListener('ready', function (e) {
  console.log('Ready');

  // Subscribe to Muninn data!
  Pebble.subscribeToSource({
    category: 'muninn',
    item: 'stats',
    limit: 1,
    onData: ({ instances }) => {
      // Use the stats here
      console.log(JSON.stringify(instances, null, 2));
    },
    onError: (err) => console.log(err.code, err.message),
  });
});
```

The response will look something like this:

> Currently `instanceId` is not meaningful, but could be in the future.

```json
[{
  "instanceId": "0",
  "properties": {
    "daysRemaining": { "numericValue": { "value": 11, "unit": "days" } },
    "batteryLife": { "numericValue": { "value": 16, "unit": "days" } },
    "dischargeRate": { "numericValue": { "value": 7, "unit": "%" } },
    "lastWeekRate": { "numericValue": { "value": 6, "unit": "%" } },
    "updatedAt": { "numericValue": { "value": 1795106567182, "unit": "ms" } }
  }
}]
```

### Plugin Consumers

These watchapps or watchfaces consumer from the Muninn plugin to provide stats
in other ways.

> Want to be listed here? Let me know in the
> [Discord project](https://discord.com/channels/221364737269694464/1444392721539403868).

* [Tangent by astosia](https://apps.rebble.io/en_US/application/6a7a1b2ebb2e890009f6b103)

## Backend

The extended sample history saved in JS-side storage can be uploaded to the
backend, which assigns a 6-character short code for each watch token, and allows
viewing of all the data with charts and longer-term statistics. Each day,
aggregations build a global picture of typical battery life across models and
usage patterns.

It's built with TypeScript, Vite, Node.js, and deployed with Terraform into AWS.
See [backend](./backend/) for more information.

![](assets/MuninnBackend.drawio.png)

## Bugs

Please report bugs here on in the
[Discord project](https://discord.com/channels/221364737269694464/1444392721539403868)
including watch model and age (i.e.: Pebble Time Steel, from 2016) and what
kind of anomalous behavior you encountered.
