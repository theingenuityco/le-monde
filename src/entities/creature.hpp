#pragma once

#include "box2d/box2d.h"
#include "genome.hpp"
#include "neural_net.hpp"
#include "object.hpp"
#include "raylib.h"

enum CreatureFamily {
  // BASE,
  PIKI, // prey
  AIKO, // predator
  // TODO: Add more families WTF?
  // FOOD,
  // PREY,
  // PREDATOR,
  // NEUTRAL,
  // MUTANT,
  // GOD,
  // ANTI_GOD,
  // ANTI_BASE,
  // ANTI_FOOD,
  // ANTI_PREY,
  // ANTI_PREDATOR,
  // ANTI_NEUTRAL,
  // ANTI_MUTANT,
  // ANTI_GOD,
  // ANTI_BASE,
};

class Creature : public Object {
public:
  CreatureFamily family;

  // Spawnposition & rotation
  b2Vec2 spawnPosition;
  b2Rot spawnRotation;

  // Physics Body
  b2BodyId bodyId{b2_nullBodyId}; // Box2D body ID
  float size{10.0f};              // Size of the creature

  // Neural Network Components
  float maxClockWaitTime{0.2f}; // Maximum time between clock ticks (in seconds)
  float clockWaitTime{0.0f};    // Time between clock ticks (in seconds)
  Genome *genome{nullptr};      // Genetic information
  std::unique_ptr<NeuralNet> nn{nullptr}; // Neural network for decision making

  // Body
  bool isBodyMoving{false};

  // Physics Properties
  // Maximum force the creature can apply
  b2Vec2 maxForce{100.0f, 0.0f};
  float maxSpeed{10.0f};     // Maximum speed
  float maxTorque{100.0f};   // Maximum turning force
  float maxTurnSpeed{10.0f}; // Maximum turning speed

  // Health & Energy System
  float maxHp{10.0f};         // Maximum health points
  float hp{10.0f};            // Current health
  float initialEnergy{20.0f}; // Starting energy
  float maxEnergy{100.0f};    // Maximum energy
  float energy{20.0f};        // Current energy

  // Food & Metabolism
  float foodCount{0.0f};     // Amount of food consumed
  float foodWait{0.0f};      // Cooldown between eating
  float metabolicCost{0.2f}; // Base energy cost
  float movementCost{0.8f};  // Energy cost for movement

  // Vision System
  float visionAngle{120.0f};            // Total angle of vision in degrees
  float visionRange{100.0f};            // How far the creature can see
  int numVisionZones{3};                // Number of vision zones
  int numRayCastsPerZone{12};           // Number of raycasts per zone
  std::vector<b2RayCastInput> rayCasts; // Store raycast inputs

  // Life Cycle
  float age{0.0f};     // Creature's age
  float bornOn{0.0f};  // Birth timestamp
  float diedOn{0.0f};  // Death timestamp
  bool isDead{false};  // Death state
  bool isBorn{false};  // Birth state
  float fitness{0.0f}; // Evolutionary fitness score

  Creature(b2WorldId worldId, CreatureFamily family, b2Vec2 position,
           b2Rot rotation);

  void ready() override;
  void readyBody(b2Vec2 position, b2Rot rotation);
  void readyRayCasts();

  void addGenome(Genome *genome);

  void processHp(float delta);
  void processAge(float delta);
  void processLivingCost(float delta);
  void processCooldowns(float delta);
  void processNeuralNet(float delta);

  // Sensing
  std::vector<double> sense() const;
  std::vector<double> senseState() const;
  std::vector<double> sensePhysicalState() const;
  std::vector<double> senseItemsInSight() const;

  // Actions
  void act(const std::vector<double> &actions);
  void actMove(const double action);
  void actTurn(const double action);

  void deductHp(float damage);
  void deductEnergy(float cost);
  float getFitness() const;

  // Life cycle methods
  void die();
  void update() override;

  // Draw
  void draw() override;
  void drawBody();
  void drawEyes();
};

// class_name Creature
// extends Node

// enum ACTION {
// 	MOVE,
// 	TURN,
// }

// # signals
// signal death(organism: Creature)

// # hp
// var _max_hp = 10.0
// var _hp = _max_hp

// # energy
// var _initial_energy = 20.0
// var _max_energy = 100.0
// var _energy = _initial_energy

// # sense
// var _food_count = 0
// var _food_wait = 0.0

// # metabolism
// var _metabolic_cost = 0.2
// var _movement_cost = 0.8

// # neural network
// var _genome: Genome
// var _nn: NeuralNet

// # clock
// var _clock: Timer
// var _clock_speed = 2

// # life-cycle
// var _born_on
// var _died_on
// var _is_dead = false
// var _is_born = false
// var _age = 0.0

// # public
// var family = Constants.Family.BASE

// @onready var body: CreatureBody = $Body

// func _ready() -> void:
// 	add_to_group("creatures")
// 	_ready_body()
// 	_ready_clock()

// func _ready_body() -> void:
// 	body.contact_monitor = true
// 	body.max_contacts_reported = 1
// 	body.body_entered.connect(_on_collision_body_entered)

// func _ready_clock() -> void:
// 	_clock = Timer.new()
// 	_clock.timeout.connect(_on_clock_timeout)
// 	add_child(_clock)
// 	_clock.wait_time = 1.0 / _clock_speed
// 	_is_born = true
// 	_born_on = Time.get_unix_time_from_system()
// 	_clock.start()

// func _process(delta) -> void:
// 	if _is_born and not _is_dead:
// 		_process_hp(delta)
// 		_process_age(delta)
// 		_process_living_cost(delta)
// 		_process_cooldowns(delta)

// func _process_hp(_delta: float) -> void:
// 	if _hp <= 0:
// 		_die()

// func _process_age(delta: float) -> void:
// 	_age += delta

// func _process_living_cost(delta: float) -> void:
// 	var cost = _metabolic_cost * delta
// 	if body.is_moving:
// 		cost += _movement_cost * delta
// 	_deduct_energy(cost)

// func _process_cooldowns(delta: float) -> void:
// 	if _food_wait > 0:
// 		_food_wait -= delta

// func _on_collision_body_entered(collision_body: Node) -> void:
// 	if collision_body is ConsumableBody:
// 		var fruit: Consumable = collision_body.get_parent()
// 		if _energy <= _max_energy - fruit.ENERGY_VALUE and _food_wait <=
// 0: 			_food_count += 1 			_energy +=
// fruit.ENERGY_VALUE 			fruit.queue_free()
// _food_wait = 1.0

// func _on_clock_timeout() -> void:
// 	if _is_born and not _is_dead:
// 		# fitness
// 		_genome.fitness = get_fitness()
// 		# senses and actions
// 		var senses = _sense()
// 		var actions = _nn.update(senses)
// 		_act(actions)

// func _act(actions: Array[float]) -> void:
// 	body.curr_actions = actions

// func _sense() -> Array[float]:
// 	var senses: Array[float] = []
// 	senses.append_array(_sense_state())
// 	senses.append_array(body.sense_physical_state())
// 	senses.append_array(body._sense_items_in_sight())
// 	return senses

// func _sense_state() -> Array[float]:
// 	var senses: Array[float] = []
// 	senses.append(remap(_hp, 0, _max_hp, 0, 1))
// 	senses.append(remap(_energy, 0, _max_energy, 0, 1))
// 	return senses

// func get_fitness() -> float:
// 	var _fitness = 0.0
// 	_fitness += _food_count
// 	return _fitness

// func _die() -> void:
// 	_is_dead = true
// 	_died_on = Time.get_unix_time_from_system()
// 	_clock.stop()
// 	_genome.fitness = get_fitness()
// 	death.emit(self)

// func _deduct_hp(damage: float) -> void:
// 	if damage > _hp:
// 		_hp = 0
// 	else:
// 		_hp -= damage

// func _deduct_energy(cost: float) -> void:
// 	var diff = _energy - cost
// 	if diff < 0:
// 		_energy = 0
// 		_deduct_hp(absf(diff))
// 	else:
// 		_energy -= cost

// func add_genome(input_genome: Genome) -> void:
// 	_genome = input_genome
// 	_nn = NeuralNet.new(_genome._params, _genome.neurons, _genome.links)

// creature body
// @tool
// class_name CreatureBody
// extends RigidBody2D

// var _size = 10.0

// # traits
// var _thrust = Vector2(200, 0)
// var _torque = 200.0

// # vision
// var _vision_range = 1000.0
// var _vision_angle = (TAU) / 3  # 180 deg
// var _ray_casts: Array[RayCast2D] = []
// var _no_of_vision_zones = 1
// var _no_of_ray_casts_per_zone = 18

// var is_moving = false
// var curr_actions = []

// func _ready() -> void:
// 	_ready_collision_objects()
// 	_ready_raycasts()

// func _ready_collision_objects() -> void:
// 	var collision_body = $CollisionBody
// 	collision_body.shape.radius = _size / 2

// func _ready_raycasts() -> void:
// 	# Create ray casters and append them in an array
// 	var cast_angle = - _vision_angle / 2
// 	var no_of_ray_casts = _no_of_vision_zones * _no_of_ray_casts_per_zone
// 	var cast_arc = _vision_angle / (no_of_ray_casts - 1)
// 	for i in no_of_ray_casts:
// 		var caster = RayCast2D.new()
// 		var cast_point = Vector2(_vision_range, 0).rotated(cast_angle)
// 		caster.enabled = false
// 		caster.target_position = cast_point
// 		caster.collide_with_areas = false
// 		caster.collide_with_bodies = true
// 		add_child(caster)
// 		_ray_casts.push_front(caster)
// 		cast_angle += cast_arc

// func _integrate_forces(state):
// 	if not curr_actions.is_empty():
// 		_action_move(state)
// 		_action_turn(state)

// func _action_move(state: PhysicsDirectBodyState2D) -> void:
// 	#var wants_to_move_up = actions[ACTION.MOVE_UP] > 0.5 if is_auto else
// Input.is_action_pressed("ui_up") 	#var wants_to_move_down =
// actions[ACTION.MOVE_DOWN] > 0.5 if is_auto else
// Input.is_action_pressed("ui_down") 	var final_force = Vector2.ZERO 	var
// move_intensity = remap(curr_actions[Piki.ACTION.MOVE], 0, 1, -1, 1) 	if
// move_intensity < -0.2 or move_intensity > 0.2: 		is_moving = true
// if move_intensity > 0: 			final_force =
// _thrust.rotated(rotation) * move_intensity 		elif move_intensity < 0:
// 			final_force = -1 * _thrust.rotated(rotation) * 0.2 *
// move_intensity

// 	state.apply_force(final_force)

// func _action_turn(state: PhysicsDirectBodyState2D) -> void:
// 	var turn_intensity = remap(curr_actions[Piki.ACTION.TURN], 0, 1, -1, 1)
// 	if turn_intensity < -0.2 or turn_intensity > 0.2:
// 		state.apply_torque(turn_intensity * _torque)

// #func action_rest(delta: float) -> void:
// 	#var wants_to_rest = curr_actions[Piki.ACTION.REST] > 0.7
// 	#if wants_to_rest and not is_moving:
// 		#if hp < max_hp:
// 			#hp += 1.0 * delta
// 			#consume_energy(1.0 * delta)

// func sense_physical_state() -> Array[float]:
// 	var senses: Array[float] = []
// 	senses.append(remap(linear_velocity.length(), 0, _thrust.length(), 0,
// 1)) 	senses.append(remap(linear_velocity.angle(), -PI, PI, -1, 1))
// 	senses.append(remap(rotation, -PI, PI, -1, 1))
// 	return senses

// func _sense_items_in_sight() -> Array[float]:
// 	var senses: Array[float] = []
// 	# get the distance to the nearest obstacles
// 	for zone_index in _no_of_vision_zones:
// 		var relative_distance = 1.0
// 		var relative_angle = 0.0
// 		var item_type = 0.0

// 		for index in _no_of_ray_casts_per_zone:
// 			var caster_index = (zone_index *
// _no_of_ray_casts_per_zone) + index 			var caster =
// _ray_casts[caster_index] 			caster.force_raycast_update()
// if caster.is_colliding(): 				var collision_item =
// caster.get_collider() 				var collision =
// caster.get_collision_point()

// 				var distance =
// global_position.distance_to(collision) 				var
// angle = get_angle_to(collision) 				var
// _relative_distance = remap(distance, 0, _vision_range, 0, 1)
// var _relative_angle = remap(angle, -PI, PI, -1, 1)
// var _item_type = _sense_item_type(collision_item)

// 				if _relative_distance < relative_distance:
// 					relative_distance = _relative_distance
// 					relative_angle = _relative_angle
// 					item_type = _item_type

// 		senses.append(relative_distance)
// 		senses.append(relative_angle)
// 		senses.append(item_type)

// 		relative_distance = 1.0
// 		relative_angle = 1.0
// 		item_type = 0.0

// 	return senses

// func _sense_item_type(collision_item: Node2D) -> float:
// 	var _item_type = 0.0
// 	if collision_item is ConsumableBody:
// 		_item_type = 1.0
// 	elif collision_item is PlantBody:
// 		_item_type = 0.2
// 	elif collision_item is AikoBody:
// 		_item_type = -0.9
// 	elif collision_item is PikiBody:
// 		_item_type = 0.8
// 	elif collision_item is WorldBounds:
// 		_item_type = 0.1
// 	return _item_type

// creature body render
// @tool
// class_name CreatureBodyRender
// extends Node2D

// var _color = Color.ROYAL_BLUE
// var _size = 10.0
// var _radius = _size / 2

// var _vision_angle = (TAU) / 3  # 180 deg

// func _process(_delta: float) -> void:
// 	if Engine.is_editor_hint():
// 		queue_redraw()

// func _draw_body() -> void:
// 	draw_circle(position, _radius, _color, true)

// func _draw_eyes() -> void:
// 	var eye_radius = 0.4 * _radius
// 	var eye_positions = [
// 		Vector2(_radius, 0).rotated(rotation + (_vision_angle / 2)),
// 		Vector2(_radius, 0).rotated(rotation - (_vision_angle / 2)),
// 	]
// 	for eye_pos in eye_positions:
// 		draw_circle(eye_pos, eye_radius, Color.WHITE, true)
// 		draw_circle(eye_pos, 1, Color.BLACK, true)

// func _draw() -> void:
// 	_draw_body()
// 	_draw_eyes()
