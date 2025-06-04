# libgame 🎮

A modern C++20 game development library that provides utilities and abstractions for building 2D games and simulations.

## ✨ Features

- **Raylib Integration**: Clean C++ wrapper around Raylib graphics library
- **Camera System**: Advanced camera controls with zoom, pan, and coordinate transformations
- **Input Management**: Simplified input handling for mouse, keyboard, and gamepad
- **Resource Management**: Texture and asset loading with automatic cleanup
- **Physics Integration**: Helper utilities for Box2D physics engine
- **Cross-Platform**: Works on Windows, macOS, and Linux

## 🛠️ Dependencies

- **C++20** compatible compiler
- **Raylib** (≥5.5) - Graphics and input handling
- **CMake** (≥3.15) - Build system

## 🚀 Quick Start

### As a Standalone Library

```cpp
#include "game.hpp"
#include "camera.hpp"

int main() {
    Game& game = Game::getInstance();
    
    // Initialize window
    game.init(800, 600, "My Game");
    
    // Create camera
    auto camera = std::make_unique<Camera>();
    camera->setZoom(1.0f);
    
    // Game loop
    while (!game.shouldClose()) {
        game.beginFrame();
        
        // Your game logic here
        
        game.endFrame();
    }
    
    return 0;
}
```

### Integration with CMake

```cmake
# Add libgame to your project
add_subdirectory(path/to/libgame)

# Link to your target
target_link_libraries(your_target PUBLIC le_monde_game)
target_include_directories(your_target PUBLIC path/to/libgame/src)
```

## 📁 Structure

```
libgame/
├── src/
│   ├── game.hpp/cpp          # Main game engine singleton
│   ├── camera.hpp/cpp        # Camera system with transformations
│   ├── coordinate.hpp        # World/screen coordinate conversions
│   └── ...                   # Additional utilities
├── LICENSE                   # MIT License
└── README.md                 # This file
```

## 🎯 Use Cases

- **2D Game Development**: Build games with physics and graphics
- **Simulations**: Create scientific or educational simulations
- **Prototyping**: Rapid game prototyping with minimal setup
- **Learning**: Educational projects for game development

## 🤝 Contributing

This library is part of the Le Monde project but can be used independently. Contributions are welcome!

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

## 📄 License

This library is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

You are free to use this library in any project, including commercial applications.

## 🔗 Related Projects

- **[Le Monde](../../README.md)** - Evolutionary simulation using this library
- **[libneatga](../libneatga/README.md)** - NEAT genetic algorithm implementation

---

**Happy Game Development!** 🎮✨ 