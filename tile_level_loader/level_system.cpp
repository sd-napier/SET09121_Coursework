#include "level_system.hpp"
#include "../game_parameters.hpp"
#include <fstream>
#include <iostream>

std::unique_ptr<LevelSystem::Tile[]> LevelSystem::_tiles;
int LevelSystem::_width;
int LevelSystem::_height;
sf::Vector2f LevelSystem::_offset(0.0f, 0.0f);
sf::Vector2f LevelSystem::_start_position;
sf::Texture LevelSystem::_tileset_texture;

float LevelSystem::_tile_size(100.f);
std::vector<std::unique_ptr<sf::RectangleShape>> LevelSystem::_sprites;

std::map<LevelSystem::Tile, sf::Color> LevelSystem::_colors{
    {WALL, sf::Color::White}, {END, sf::Color::Red}};

int LevelSystem::get_height() { return _height; }
int LevelSystem::get_width() { return _width; }

sf::Color LevelSystem::get_color(LevelSystem::Tile t) {
  auto it = _colors.find(t);
  if (it == _colors.end()) {
    _colors[t] = sf::Color::Transparent;
  }
  return _colors[t];
}

void LevelSystem::set_color(LevelSystem::Tile t, sf::Color c) {
  _colors[t] = c;
}

void LevelSystem::load_level(const std::string &path, float tile_size) {
  _tile_size = tile_size;
  if (_tileset_texture.getSize().x == 0) {
    if (!_tileset_texture.loadFromFile("resources/textures/Tileset_Cave.png")) {
      throw std::string("Failed to load cave tileset");
    }
  }
  int w = 0, h = 0;
  sf::Vector2i start_tile;
  std::string buffer;

  // Load in file to buffer
  std::ifstream f(path);
  if (f.good()) {
    f.seekg(0, std::ios::end);
    buffer.resize(f.tellg());
    f.seekg(0);
    f.read(&buffer[0], buffer.size());
    f.close();
  } else {
    throw std::string("Couldn't open level file: ") + path;
  }
  int x = 0;

  std::vector<Tile> temp_tiles;
  for (int i = 0; i < buffer.size(); ++i) {
    const char c = buffer[i];
    switch (c) {
    case 'w':
      temp_tiles.push_back(WALL);
      break;
    case 's':
      temp_tiles.push_back(START);
      start_tile = {x, h};
      break;
      break;
    case 'e':
      temp_tiles.push_back(END);
      break;
    case ' ':
      temp_tiles.push_back(EMPTY);
      break;
    case '+':
      temp_tiles.push_back(WAYPOINT);
      break;
    case 'n':
      temp_tiles.push_back(ENEMY);
      break;
    case '\n':
      if (w == 0) {
        w = x;
      }
      x = 0;
      h++;
      continue;
      break;
    default:
      std::cout << c << std::endl; // Don't know what this tile type is
    }
    x++;
  }

  if (temp_tiles.size() != (w * h)) {
    throw std::string("Can't parse level file") + path;
  }
  _tiles = std::make_unique<Tile[]>(w * h);
  // set static class variables for width and height
  _width = w;
  _height = h;
  _tiles = std::make_unique<Tile[]>(w * h);
  _width = w;
  _height = h;
  _start_position = get_tile_position(start_tile);
  _start_position.x += _tile_size / 2.f;
  _start_position.y += _tile_size - 24.f;
  std::copy(temp_tiles.begin(), temp_tiles.end(), &_tiles[0]);
  std::cout << "Level " << path << " Loaded. " << w << "x" << h << std::endl;
  build_sprites();
}

void LevelSystem::build_sprites() {
  _sprites.clear();
  for (int y = 0; y < LevelSystem::get_height(); ++y) {
    for (int x = 0; x < LevelSystem::get_width(); ++x) {
      std::unique_ptr<sf::RectangleShape> sprite_shape =
          std::make_unique<sf::RectangleShape>();
      sprite_shape->setPosition(get_tile_position({x, y}));
      sprite_shape->setSize(sf::Vector2f(_tile_size, _tile_size));
      Tile tile = get_tile({x, y});
      if (tile == WALL) {
        sprite_shape->setTexture(&_tileset_texture);
        // This bit here is crucial and took a lot of time and error to get
        // right, it selects the correct texture from the texture sheet
        // according to position
        sprite_shape->setTextureRect(sf::IntRect(96, 0, 48, 32));
        sprite_shape->setFillColor(sf::Color::White);
      } else {
        sprite_shape->setFillColor(get_color(tile));
      }
      _sprites.push_back(std::move(sprite_shape));
    }
  }
}

sf::Vector2f LevelSystem::get_tile_position(sf::Vector2i position) {
  float level_width = _width * _tile_size;
  float level_height = _height * _tile_size;
  float offset_x = (Parameters::game_width - level_width) / 2.f;
  float offset_y = (Parameters::game_height - level_height) / 2.f;
  return sf::Vector2f(position.x * _tile_size + offset_x,
                      position.y * _tile_size + offset_y);
}

LevelSystem::Tile LevelSystem::get_tile(sf::Vector2i p) {
  if ((p.x >= _width || p.y >= _height) || (p.x < 0 || p.y < 0)) {
    return EMPTY;
  }
  Tile type = _tiles[(p.y * _width) + p.x];
  return type;
}

LevelSystem::Tile LevelSystem::get_tile_at(sf::Vector2f v) {
  
  const sf::Vector2f origin = get_tile_position({0, 0});
  const sf::Vector2f local = v - origin;

  if (local.x < 0 || local.y < 0) {
    return EMPTY;
    // throw std::string("Tile out of range ");
  }
  return get_tile(sf::Vector2i(static_cast<int>(local.x / _tile_size), static_cast<int>(local.y / _tile_size)));
}

void LevelSystem::render(sf::RenderWindow &window) {
  for (size_t i = 0; i < _width * _height; ++i) {
    window.draw(*_sprites[i]);
  }
}

sf::Vector2f LevelSystem::get_start_position() { return _start_position; }

std::vector<sf::Vector2i> LevelSystem::find_tiles(LevelSystem::Tile type) {
  auto v = std::vector<sf::Vector2i>();
  for (int i = 0; i < _width * _height; ++i) {
    if (_tiles[i] == type) {
      v.push_back({i % _width, i / _width});
    }
  }

  return v;
}

std::vector<sf::Vector2i> LevelSystem::get_tiles_list(Tile type) {
  std::vector<sf::Vector2i> list;
  for (int y = 0; y < _height; ++y) {
    for (int x = 0; x < _width; ++x) {
      Tile t = get_tile({x, y});
      if (t != type) {
        continue;
      }
      list.push_back({x, y});
    }
  }
  return list;
}

std::vector<std::vector<sf::Vector2i>> LevelSystem::get_groups(Tile type) {
  std::vector<std::vector<sf::Vector2i>> groups;
  std::vector<sf::Vector2i> tile_list = find_tiles(type);
  while (!tile_list.empty()) {
    std::vector<sf::Vector2i> group;
    if (tile_list.size() == 1)
      group.push_back(tile_list[0]);
    else
      _get_group(type, tile_list.front(), tile_list, group, true);
    groups.push_back(group);

    for (sf::Vector2i pos : group) {
      int i = 0;
      for (; i < tile_list.size(); i++)
        if (tile_list[i] == pos)
          break;
      tile_list.erase(tile_list.begin() + i);
    }
  }
  return groups;
}

void LevelSystem::_get_group(Tile type, const sf::Vector2i &pos,
                             const std::vector<sf::Vector2i> &tile_list,
                             std::vector<sf::Vector2i> &group, bool vert) {
  if (in_group(pos, group))
    return;
  group.push_back(pos);
  std::vector<Tile> neighbors = {
      in_group({pos.x - 1, pos.y - 1}, tile_list)
          ? get_tile({pos.x - 1, pos.y - 1})
          : EMPTY,
      in_group({pos.x, pos.y - 1}, tile_list) ? get_tile({pos.x, pos.y - 1})
                                              : EMPTY,
      in_group({pos.x + 1, pos.y - 1}, tile_list)
          ? get_tile({pos.x + 1, pos.y - 1})
          : EMPTY,
      in_group({pos.x + 1, pos.y}, tile_list) ? get_tile({pos.x + 1, pos.y})
                                              : EMPTY,
      in_group({pos.x + 1, pos.y + 1}, tile_list)
          ? get_tile({pos.x + 1, pos.y + 1})
          : EMPTY,
      in_group({pos.x, pos.y + 1}, tile_list) ? get_tile({pos.x, pos.y + 1})
                                              : EMPTY,
      in_group({pos.x - 1, pos.y + 1}, tile_list)
          ? get_tile({pos.x - 1, pos.y + 1})
          : EMPTY,
      in_group({pos.x - 1, pos.y}, tile_list) ? get_tile({pos.x - 1, pos.y})
                                              : EMPTY};
  if (neighbors[3] == type) // look right
    _get_group(type, {pos.x + 1, pos.y}, tile_list, group,
               neighbors[3] == neighbors[4] && neighbors[7] == neighbors[6] &&
                   neighbors[3] == neighbors[2] &&
                   neighbors[7] == neighbors[0]);
  if (neighbors[7] == type) // look left
    _get_group(type, {pos.x - 1, pos.y}, tile_list, group,
               neighbors[3] == neighbors[4] && neighbors[7] == neighbors[6] &&
                   neighbors[3] == neighbors[2] &&
                   neighbors[7] == neighbors[0]);
  if (!vert)
    return;
  if (neighbors[3] == neighbors[4] && neighbors[7] == neighbors[6] &&
      neighbors[5] == type) // look down
    _get_group(type, {pos.x, pos.y + 1}, tile_list, group, true);
  if (neighbors[3] == neighbors[2] && neighbors[7] == neighbors[0] &&
      neighbors[1] == type) // look up
    _get_group(type, {pos.x, pos.y - 1}, tile_list, group, true);
}

bool LevelSystem::in_group(const sf::Vector2i &pos,
                           const std::vector<sf::Vector2i> &group) {
  for (const sf::Vector2i &p : group)
    if (p == pos)
      return true;
  return false;
}
