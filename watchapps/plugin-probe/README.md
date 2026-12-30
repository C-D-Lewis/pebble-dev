# plugin-probe

* [Introduction](#introduction)
* [Testing watchapp](#testing-watchapp)
* [Default plugins](#default-plugins)

## Introduction

A Pebble watchapp that helps with Pebble plugin development, created for the
Rebble
[Hackathon #00(c)3](https://rebble.io/2026/12/15/a-decade-of-rebble.html).

Goals:

- [x] Info on built-in plugins
- [x] List all available plugins
- [x] List all sources & actions with some details
- [x] Show permissions required (app and README)
- [ ] Clear state when reloading new sources/actions
- [ ] Easily test a source or action (if defaults allowed)
- [ ] Dump data to console when tested for copying
- [ ] Menu icon, name, appstore content

## Testing watchapp

WIP - an app to list and test installed plugins from the watch without attaching
dev tools. General workflow:

* Loading window
* List of plugins with name, and summary of sources and actions
* Click on plugin
* List of sources and actions with name, and summary of properties/parameters
* If a source or action with 0 parameters (for now), send test request
* When source data or action result available, transfer some formatted result
  summary to the watch.

Concept:

![](assets/concept.png)

## Default plugins

The Pebble mobile app offers several 'built-in' or default plugins, which are
detailed here. Sources provide the listed properties. The UUIDs are required to
trigger actions with the listed parameters.

#### Phone (`00000000-0000-0000-0001-000000000001`)

- Source `phone/phone_state`
  - `battery_level`: `numericValue`, `shortText`
  - `cell`: `shortText`
  - `wifi`: `boolean`, `shortText`
  - `mobile_data`: `boolean`, `shortText`

#### Calendar (`00000000-0000-0000-0001-000000000004`)

Permissions: `Calendar`

- Source `calendar/event`
  - `name`: `shortText`, `longText`
  - `location`: `shortText`, `longText`
  - `description`: `longText`
  - `starts_at`: `shortText`, `longText`, `timestamp`
  - `ends_at`: `shortText`, `timestamp`
  - `all_day`: `boolean`
  - `calendar`: `shortText`

#### Watch Settings (`00000000-0000-0000-0001-000000000006`)

Permissions: `ReadWatchSettings`, `WriteWatchSettings`

- Source `watch/switch_setting`
  - `name`: `shortText`
  - `value`: `boolean`

- Source `watch/number_setting`
  - `name`: `shortText`
  - `value`: `numericValue`

- Source `watch/text_setting`
  - `name`: `shortText`
  - `value`: `shortText`

- Source `watch/app_setting`
  - `name`: `shortText`
  - `value`: `longText`

- Action `set_on`
  - `instanceId`: `string`
  - `on`: `boolean`

- Action `set_value`
  - `instanceId`: `string`
  - `value`: `string`

#### Watch State (`00000000-0000-0000-0001-000000000007`)

Permissions: `LaunchApps`

- Source `watch/app`
  - `name`: `shortText`
  - `type`: `shortText`

- Action `launch_app`
  - `uuid`: `string`
  - `instanceId`: `string`

- Action `launch_previous_app`
  - None

#### Find My Phone (`00000000-0000-0000-0001-000000000008`)

Permissions: `FindMyPhone`

- Source `phone/find_my_phone`
  - `ringing`: `boolean`

- Action `ring`
  - None

- Action `stop`
  - None

#### Music (`00000000-0000-0000-0001-000000000003`)

Permissions: `ReadMusic`, `ControlMusic`

- Source `music/track`
  - `title`: `shortText`, `longText`
  - `artist`: `shortText`, `longText`
  - `album`: `shortText`, `longText`
  - `playing`: `boolean`, `shortText`
  - `artwork`: `image`

- Action `set_playing`
  - `on`: `boolean`

- Action `next_track`
  - None

- Action `previous_track`
  - None

#### Notifications (`00000000-0000-0000-0001-000000000005`)

Permissions: `Notifications`

- Source `notifications/notification`
  - `name`: `shortText`, `longText`
  - `body`: `shortText`, `longText`
  - `app`: `shortText`
  - `package`: `longText`
  - `app_icon`: `image`

#### Timers & Alarms (Index) (`00000000-0000-0000-0002-000000000001`)

- Action `set_alarm`
  - `time_hours`: `number`
  - `time_minutes`: `number`
  - `label`: `string`

- Action `set_timer`
  - `time_human`: `string`

#### Beeper (Index) (`00000000-0000-0000-0002-000000000002`)

- Action `send_instant_message`
  - `contact_name`: `string`
  - `text`: `string`

#### Notes (Index) (`00000000-0000-0000-0002-000000000003`)

- Action `create_note`
  - `text`: `string`
  - `destination`: `string`

#### Reminders (Index) (`00000000-0000-0000-0002-000000000004`)

- Action `create_reminder`
  - `date_time_human`: `string`
  - `duration_human`: `string`
  - `notification_hours_before`: `number`
  - `message`: `string`
  - `destination`: `string`

- Action `create_location_reminder`
  - `place`: `string`
  - `message`: `string`

#### Lists (Index) (`00000000-0000-0000-0002-000000000005`)

- Action `create_list_item`
  - `list_name`: `string`
  - `message`: `string`
  - `reminder_date_time_human`: `string`
  - `destination`: `string`

- Action `create_list`
  - `list_name`: `string`

#### Weather (`00000000-0000-0000-0001-000000000002`)

Permissions: `Location`

- Source `weather/location`
  - `name`: `shortText`
  - `temperature`: `shortText`, `longText`, `numericValue`
  - `feels_like`: `shortText`, `longText`, `numericValue`
  - `high`: `shortText`, `longText`, `numericValue`
  - `low`: `shortText`, `longText`, `numericValue`
  - `condition`: `shortText`, `longText`, `icon`, `image`
  - `condition_code`: `longText`
  - `uv_index`: `numericValue`, `shortText`
  - `precipitation`: `numericValue`, `shortText`
  - `hourly_temperature`: `series.numericValue`, `series.shortText`
  - `hourly_condition`: `series.shortText`, `series.icon`, `series.image`
  - `hourly_condition_code`: `series.longText`
  - `hourly_precipitation`: `series.numericValue`, `series.shortText`
  - `hourly_precipitation_amount`: `series.numericValue`, `series.shortText`
  - `daily_high`: `series.numericValue`, `series.shortText`
  - `daily_low`: `series.numericValue`, `series.shortText`
  - `daily_condition`: `series.shortText`, `series.icon`, `series.image`
  - `daily_condition_code`: `series.longText`
  - `daily_precipitation`: `series.numericValue`, `series.shortText`
  - `daily_sunrise`: `series.timestamp`
  - `daily_sunset`: `series.timestamp`
  - `wind_speed`: `numericValue`, `shortText`
  - `wind_direction`: `numericValue`
  - `humidity`: `numericValue`, `shortText`
  - `utc_offset`: `numericValue`
  - `sunrise`: `timestamp`
  - `sunset`: `timestamp`

#### Preferences (`00000000-0000-0000-0001-000000000009`)

Permissions: `Location`

- Source `preferences/units`
  - `locale`: `shortText`
  - `temperature`: `shortText`
  - `distance`: `shortText`
  - `wind_speed`: `shortText`
  - `pressure`: `shortText`
  - `precipitation`: `shortText`
  - `clock`: `shortText`

- Source `preferences/complications`
  - `category`: `shortText`
  - `item`: `shortText`
  - `index`: `numericValue`
  - `property`: `shortText`

- Source `preferences/weather_location`
  - `name`: `shortText`
  - `latitude`: `numericValue`
  - `longitude`: `numericValue`
  - `current`: `boolean`
