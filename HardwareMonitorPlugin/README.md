# HardwareMonitor plugin (bundled with Lite x64 builds)

Prebuilt HardwareMonitor plugin from the TrafficMonitorPlugins project, bundled with
the x64 Lite build so temperature and other hardware sensors are available out of the box.

- Source: https://github.com/zhongyang219/TrafficMonitorPlugins/releases/tag/HardwareMonitor_V1.0.1
- License: MIT (see `LICENSE`)

## Files

- `HardwareMonitor.dll` → `plugins\HardwareMonitor.dll` next to `TrafficMonitor.exe`
- `zh-CN\HardwareMonitor.resources.dll` → `zh-CN\HardwareMonitor.resources.dll` next to `TrafficMonitor.exe`
- `OpenHardwareMonitorApi\LibreHardwareMonitorLib.dll` (already in the repository) → `LibreHardwareMonitorLib.dll` next to `TrafficMonitor.exe`

The x64 Release CI workflow performs these copies automatically. For local builds,
copy the three files into `Bin\x64\Release (lite)` as described above.

## Notes

- The Lite executable is not elevated by default. The plugin can be loaded without
  administrator rights, but reading sensors such as CPU temperature requires running
  `TrafficMonitor.exe` as administrator.
- Monitor items (for example a temperature item) still need to be added in the plugin
  manager ("插件管理 → 硬件监控插件 → 选项 → 添加监控项") and enabled in display settings.
- The displayed item name comes from the LibreHardwareMonitor sensor name (for example
  `Core Average`) rather than the built-in standard-edition temperature labels; it can
  be customized in the plugin display string settings.
