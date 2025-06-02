#pragma once
#include "creature.hpp"
#include "texture_manager.hpp"

// class_name Piki
// extends Creature

// const ENERGY_VALUE = Constants.PIKI_ENERGY_VALUE

// func _init() -> void:
// 	_max_hp = Constants.PIKI_MAX_HP
// 	_initial_energy = Constants.PIKI_INITIAL_ENERGY
// 	_max_energy = Constants.PIKI_MAX_ENERGY
// 	_clock_speed = Constants.PIKI_CLOCK_SPEED
// 	family = Constants.Family.PIKI

// func _ready() -> void:
// 	super()
// 	add_to_group("pikis")

class Pikis : public Creature {
public:
  Pikis(b2WorldId worldId, CreatureFamily family, b2Vec2 position,
        b2Rot rotation);
  void ready() override;
  void readyBody();
  void draw() override;
  void drawBody();
  void drawEyes();

private:
  static constexpr const char *PIKI_TEXTURE_KEY = "piki";
  void readyTexture();
};
