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
  static constexpr float player_weight = 7.f;
  static constexpr float player_jump = 180.f;
  static constexpr float player_impulse = 40.f;
  static constexpr float player_max_vel[2] = {500.f, 800.f};
  static constexpr float player_friction = 40.f;
  static constexpr float player_restitution = 0.0f;

  // Scoring and timing
  // Keeping these vaiables here together allows for quick adjustments to the
  // game difficulty and scoring system. With appropriate comments to explains
  // each variable.
  static constexpr float level_time =
      90.f; // seconds on the clock for the whole run
  static constexpr float hit_penalty = 10.f; // seconds lost when a rat hits you
  static constexpr float hit_cooldown = 1.5f; // seconds of immunity after a hit
  static constexpr float hit_range_x =
      40.f; // how close (sideways) counts as a hit
  static constexpr float hit_range_y =
      36.f; // how close (vertically) counts as a hit
  static constexpr int score_per_second =
      100; // points per second left on the clock
  static constexpr float end_screen_time =
      5.f; // seconds the win/game over screen shows
};
