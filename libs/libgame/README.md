# libgame 🎮

A modern C++20 game development library that provides utilities and abstractions for building 2D games and simulations.

## ✨ Features

- **Raylib Integration**: Clean C++ wrapper around Raylib graphics library
- **Entity System**: Flexible entity management system with support for both 2D and GUI entities
- **Advanced Camera System**: Smooth camera controls with configurable zoom limits, target following, and coordinate transformations
- **Physics Integration**: Built-in Box2D physics world management and coordinate system mapping
- **Input Management**: Simplified input handling through Raylib integration
- **Cross-Platform**: Works on Windows, macOS, and Linux

## 🛠️ Dependencies

- **C++20** compatible compiler
- **Raylib** (≥4.5.0) - Graphics and input handling
- **Box2D** - Physics engine
- **CMake** (≥3.15) - Build system

## 🚀 Quick Start

### As a Standalone Library

```cpp
#include "game.hpp"
#include "camera.hpp"

int main() {
    // Get game instance
    Game& game = Game::getInstance();
    
    // Physics world is automatically created
    
    // The game camera is managed by the Game class
    game.gameCamera->setZoom(1.0f);
    
    // Game loop
    game.start();  // This will run the main game loop
    
    return 0;
}
```

### Adding Entities

```cpp
#include "entity.hpp"

// Create a custom entity
class MyEntity : public Entity {
public:
    MyEntity() : Entity(EntityType::Entity2D) {
        // Initialize entity properties
    }
    
    void update() override {
        // Update logic
    }
    
    void draw() override {
        // Drawing logic
    }
};

// Add entity to game
auto entity = std::make_unique<MyEntity>();
Game::getInstance().addEntity(std::move(entity));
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
│   ├── game.hpp/cpp        # Main game engine singleton
│   ├── camera.hpp/cpp      # Camera system with smooth transitions
│   ├── coordinate.hpp      # World/screen coordinate conversions
│   ├── entity.hpp/cpp      # Base entity system
│   └── ...                 # Additional utilities
├── LICENSE                 # MIT License
└── README.md              # This file
```

## 🔑 Key Components

### Game Class
- Singleton pattern for global game state
- Manages physics world and camera
- Handles entity lifecycle and updates
- Provides main game loop

### GameCamera
- Smooth camera transitions
- Configurable zoom limits and speeds
- Target following capability
- Zoom inversion option

### Entity System
- Support for both 2D and GUI entities
- Deferred entity removal
- Automatic lifecycle management
- Easy integration with physics system

### Coordinate System
- Seamless conversion between screen and world coordinates
- Pixels Per Meter (PPM) scaling
- Box2D physics world integration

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