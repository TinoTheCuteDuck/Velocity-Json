# Velocity-Json
```
// ================================================================
// __      ________ _      ____   _____ _____ _________     __
// \ \    / /  ____| |    / __ \ / ____|_   _|__   __\ \   / /
//  \ \  / /| |__  | |   | |  | | |      | |    | |   \ \_/ /
//   \ \/ / |  __| | |   | |  | | |      | |    | |    \   /
//    \  /  | |____| |___| |__| | |____ _| |_   | |     | |
//     \/   |______|______\____/ \_____|_____|  |_|     |_|
//
//       _  _____  ____  _   _
//      | |/ ____|/ __ \| \ | |
//      | | (___ | |  | |  \| |
//  _   | |\___ \| |  | | . ` |
// | |__| |____) | |__| | |\  |
//  \____/|_____/ \____/|_| \_|
//
// The JSON parser used for Velocity Engine
// ================================================================

// Copyright (c) 2026 TinoTheCuteDuck
// SPDX-License-Identifier: MIT
```
Velocity Json is the JSON library used by **Velocity-Engine**.  
It's small, lightweight and decently fast for its purposes.

# Benchmarks

The current parsing speed is approximately **50 MB/s** across the tested file sizes on a Ryzen 7 7800x3D.

# Usage

```
1. Load the json file or string with JsonValue = JsonParser::load(Filepath);
2. Index the object or array you want with the [] operator.
3. Retrieve the final value with JsonValue.get<type>(); or JsonValue.getVector<type>(); or JsonValue.getMap<type>();
```

# Installation

Download the zip and link against it in your CMakeLists.txt file or download it as a git submodule and link against it in your CMakeLists.txt file.