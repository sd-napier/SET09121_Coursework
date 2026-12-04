#pragma once
#define M_PI 3.14159265358979323846

/*
A series of static parameters to define how the game is constructed,
where the resources are and what the physics properties of the character are.
*/
struct Parameters {
  static constexpr int game_width = 1920;
  static constexpr int game_height = 1080;
  static constexpr float tile_size = 48.0f;
  static constexpr char const *level_1 = "resources/levels/level_1.txt";
  static constexpr char const *level_2 = "resources/levels/level_2.txt";
  static constexpr float player_size[2] = {48.f, 48.f};
  static constexpr float player_weight = 6.f;
  static constexpr float player_jump = 100.f;
  static constexpr float player_impulse = 40.f;
  static constexpr float player_max_vel[2] = {500.f, 800.f};
  static constexpr float player_friction = 40.f;
  static constexpr float player_restitution = 0.0f;
};
