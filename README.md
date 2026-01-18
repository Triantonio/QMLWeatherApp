# MiniWeatherClient

Mini Weather Client is a desktop application built with **Qt 6 (QML + C++)** that fetches weather data from the **World Weather Online** API and presents key information in a lightweight UI.

## Demo

![Demostration](resources/video/Demostration.gif)

## Features

- Search weather by location.
- Current and daily data:
  - Current, minimum, and maximum temperature.
  - Feels-like temperature.
  - Humidity, pressure, and precipitation.
  - UV index.
  - Wind direction and speed.
  - Weather description.
- QML-based interface with reusable components and sunny-rainy visuals.

## Requirements

- **Qt 6.5+** with `Qt6::Quick` and `Qt6::Core` modules.
- **CMake 3.16+**.
- A C++ compiler supported by Qt (MSVC, Clang, or GCC).
- A valid API key from [World Weather Online](https://www.worldweatheronline.com/).

## Configuration

The app reads the API key from a local `UserSettings.json` file located in the same directory where the binary is executed.

Example:

```json
{
  "UserApiKey": "YOUR_API_KEY_HERE"
}
```

## Build and run

```bash
cmake -S . -B build
cmake --build build
```

Run the application:

```bash
./build/appMiniWeatherClient
```

> On Windows, the binary will be in `build/Debug/appMiniWeatherClient.exe` or `build/Release/appMiniWeatherClient.exe` depending on your configuration.

## Project structure

```
.
├─ assets/               # QML assets (animations/icons)
├─ include/              # C++ headers
├─ src/                  # C++ implementation (API manager)
├─ qml/                  # QML components
├─ resources/            # Qt resources (icons, gif, etc.)
├─ Main.qml              # Main view
├─ main.cpp              # Entry point
└─ CMakeLists.txt        # Build system
```

## Notes

- The app creates a `Request.json` file with the API response for local reference.
- If the API key is invalid or `UserSettings.json` is missing, the request will fail.

## License

This project does not currently specify a license.