# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a Pebble smartwatch application - specifically a watchface called "SMPL" that displays time in a simple format with hours and minutes on separate lines. The project uses the Pebble SDK v3 and targets all Pebble platforms (aplite, basalt, chalk, diorite, emery).

## Build System

The project uses the Pebble SDK's waf-based build system:

- **Build command**: `pebble build`
- **Clean build**: `pebble clean && pebble build`
- **Install to emulator**: `pebble install --emulator <platform>` (e.g. `basalt`, `chalk`)
- **Install to phone**: `pebble install --phone`
- **View logs**: `pebble logs`

The build configuration is defined in `wscript` using Python-based waf build rules.

## Project Structure

```
src/c/           - C source files for the watchface logic
build/           - Build artifacts (auto-generated)
package.json     - Pebble app metadata and dependencies
wscript          - Build configuration
```

## Key Files

- `src/c/smpl.c` - Main watchface application code
- `package.json` - Contains app metadata, target platforms, and Pebble-specific configuration
- `build/appinfo.json` - Generated app info used by Pebble OS

## Architecture

The watchface follows standard Pebble app structure:
- Main window with two TextLayers (hours and minutes)
- Tick timer service for minute-based updates
- Proper resource management with init/deinit lifecycle
- Platform-aware UI positioning using `PBL_IF_ROUND_ELSE` macro
- 12/24 hour format detection with `clock_is_24h_style()`

## Development Workflow

1. Make changes to `src/c/smpl.c`
2. Build with `pebble build`
3. Test in emulator: `pebble install --emulator basalt`
4. Check logs: `pebble logs`

The app supports all Pebble platforms from the original Pebble (aplite) to Pebble Time Round (chalk) and newer models.