# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

---
alwaysApply: true
---

## Project Overview

This is a Pebble smartwatch watchface written in C using the Pebble SDK. The watchface displays time in a minimalist format with date and battery information.

## Supported Platforms

The app targets all Pebble watch models:
- aplite (Pebble classic)
- basalt (Pebble Time) 
- chalk (Pebble Time Round)
- diorite (Pebble 2)
- emery (Pebble Time 2)

## Commands

```bash
# Build the watchface for all platforms
pebble build

# Clean build artifacts
pebble clean

# Install on specific emulator
pebble install --emulator basalt

# Take screenshot of running emulator
pebble screenshot --no-open screenshot.png
```

## Project Structure

```
src/c/smpl.c     - Main watchface implementation
resources/fonts/ - Custom LECO font family (Light, Regular, Bold) in TTF format
package.json     - App configuration and resource definitions
wscript          - Build configuration
```

## Font Resources

The watchface uses custom LECO fonts defined in package.json:
- LECO_LIGHT_48: Light weight for hours display
- LECO_REGULAR_48: Regular weight for minutes display  
- LECO_BOLD_48: Bold weight (currently unused)
- LECO_REGULAR_16: Small size for date and battery text

## Configuration

This is configured as a watchface (`"watchface": true` in package.json). To convert to an app, change to `"watchface": false`.

## Architecture

The watchface follows standard Pebble watchface architecture:

1. **Main Entry Point**: `src/c/smpl.c` - Contains `main()`, `init()`, and `deinit()` functions
2. **Window Management**: Single main window with multiple text layers and one custom layer
3. **Time Updates**: Subscribes to `MINUTE_UNIT` tick events to refresh display
4. **Layer Hierarchy**: 
   - Date layer (top)
   - Hours layer (center, light font)
   - Minutes layer (center, regular font) 
   - Battery icon layer (custom drawing)
   - Battery text layer (bottom right)

## Key Implementation Details

- Uses `update_time()` function to refresh all display elements
- Custom `battery_icon_update_proc()` draws battery icon with fill level
- `create_text_layer()` helper function standardizes text layer creation
- Date formatting includes day abbreviation capitalization
- Supports both 12h/24h time formats via `clock_is_24h_style()`

## SDK Documentation

The full Pebble SDK documentation is available at https://developer.repebble.com.

Main Categories:
- Tutorials - Step-by-step learning (C watchface tutorial in 5 parts, advanced topics)
- Developer Guides - Comprehensive reference organized by topic

Key Sections:
- App Resources - Images, fonts, vector graphics, 256 resource limit
- User Interfaces - Layer hierarchy, TextLayer, MenuLayer, round vs rectangular displays
- Events & Services - Buttons, accelerometer, compass, health data, background workers
- Communication - Bluetooth AppMessage, PebbleKit JS/Android/iOS integration
- Graphics & Animations - Drawing APIs, property animations, vector graphics
- Debugging - App logs, GDB, common errors and solutions
- Best Practices - Multi-platform support, battery conservation, modular architecture
- Design & Interaction - Glance-first design, one-click actions, platform guidelines
- App Store Publishing - Submission requirements, assets, analytics

Key Entry Points:
- https://developer.repebble.com/tutorials/watchface-tutorial/part1 - C development start
- https://developer.repebble.com/guides/events-and-services/buttons - Button handling
- https://developer.repebble.com/guides/user-interfaces/layers - UI foundations

## Development Best Practices

- Whenever making changes, run `pebble screenshot` and view the screenshot to make sure it's what the user requested. If not, make more changes until it does what it's supposed to.

## AI Interaction Guidelines

- When given an image of a watchface to replicate, describe the target watchface in precise detail. Note every visual element present, as well as size, alignment, font weight, spacing, and location.

## AI Code Review Guidelines

- Once you think you've fulfilled the user's request, ask yourself if you see any issues with the current screenshot, and if there are any differences between the screenshot and the reference image or the user's description. If so, fix them.