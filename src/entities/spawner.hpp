#include "constants.hpp"
#include "entity.hpp"
#include "ga_manager.hpp"
#include "raylib.h"
#include "texture_manager.hpp"

class Spawner : public Entity {
public:
  b2Vec2 position;
  b2Rot rotation;
  static constexpr TextureKey TEXTURE_KEY = TextureKey::Spawner;
  static Texture2D drawTexture();
  Constants::Family family = Constants::Family::None;
  b2BodyId bodyId;
  double size = Constants::SPAWNER_SIZE;
  double areaSize = Constants::SPAWNER_AREA_SIZE;

  double maxSpawnWaitTime = 1.0;
  double spawnWaitTime = 0.0;

  Spawner();
  ~Spawner();

  void ready() override;
  void readyBody();
  //   void onCreatureDeath(Creature *creature);
  void spawn();

  void findOrCreateGa();

  void update() override;
  void updateSpawnWaitTime();

  void draw() override;
};

// @tool
// class_name Spawner
// extends Node2D

// signal spawned(creature: Creature)
// signal despawned(creature: Creature)

// const PIKI_SCENE: Resource =
// preload("res://game/Creature/creatures/Piki/Piki.tscn") const AIKO_SCENE:
// Resource = preload("res://game/Creature/creatures/Aiko/Aiko.tscn")

// var _scene_map = {
// 	Constants.Family.PIKI: PIKI_SCENE,
// 	Constants.Family.AIKO: AIKO_SCENE,
// }

// var _family := Constants.Family.NONE
// var _spawn_wait_time = 1.0

// @onready var body := $Body
// @onready var area := $Body/Area
// @onready var _body_render := $Body/Render

// func _ready() -> void:
// 	_ready_collision_areas()
// 	_ready_clock()

// func _ready_clock() -> void:
// 	var clock: Timer
// 	clock = Timer.new()
// 	add_child(clock)
// 	clock.wait_time = _spawn_wait_time
// 	clock.timeout.connect(_on_clock_timeout)
// 	clock.start()

// func _ready_collision_areas() -> void:
// 	var _body_collision := $Body/Collision
// 	var _area_collision := $Body/Area/Collision
// 	_body_collision.shape.radius = Constants.SPAWNER_BODY_SIZE / 2.0
// 	_area_collision.shape.radius = Constants.SPAWNER_AREA_SIZE / 2.0

// func _on_clock_timeout() -> void:
// 	_spawn_creature()

// func _on_creature_death(creature: Creature) -> void:
// 	GAManager::getInstance().release_genome(_family, creature._genome)
// 	creature.queue_free()
// 	despawned.emit(creature)

// func _spawn_creature() -> void:
// 	var creature: Creature = _scene_map[_family].instantiate()
// 	var ga = GAManager::getInstance().get_ga(_family)
// 	if ga == null:
// 		return
// 	var genome = ga.acquire_genome()
// 	creature.add_genome(genome)
// 	creature.death.connect(_on_creature_death)
// 	# creature.spawn.connect(_on_creature_spawn)
// 	# creature.clicked.connect(_on_creature_clicked)
// 	add_child(creature)
// 	var prox_vect = Vector2(randf_range((Constants.SPAWNER_BODY_SIZE / 2) +
// 10, 300), 0) 	creature.body.position = body.global_position +
// prox_vect.rotated(Utils.random_rotation()) 	creature.body.rotation =
// Utils.random_rotation() 	spawned.emit(creature)

// 	_body_render.get_child(0).rotation += TAU / 60

// func set_family(family: Constants.Family) -> void:
// 	_family = family
// 	_body_render.add_icon(_family)
