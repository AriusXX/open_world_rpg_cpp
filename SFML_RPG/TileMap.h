#ifndef TILEMAP_H
#define TILEMAP_H

#include <string>
#include <vector>

#include "SFML/Graphics.hpp"

/*
	A grid of square tiles loaded from a text file, where each character is one tile:

		.  grass        ,  flowers      =  dirt path
		#  stone wall   ~  water        P  player start (grass underneath)

	Walls and water are solid. The tile pictures come from one tileset image
	with every 16x16 tile side by side in a single row.
*/
class TileMap
{
private:
	// What a map character means: which picture to draw and whether it blocks movement
	struct TileType
	{
		char symbol;
		int sheetColumn;
		bool solid;
	};

	static const std::vector<TileType> TILE_TYPES;
	static constexpr int SHEET_TILE_SIZE = 16; // tile size in the tileset image

	sf::Texture tileset;
	sf::Sprite tileSprite{ tileset }; // one sprite, reused to draw every tile

	int width;      // in tiles
	int height;     // in tiles
	float tileSize; // on screen, in pixels (16 x scale)
	std::vector<int> tiles; // index into TILE_TYPES, row by row
	sf::Vector2f spawnPoint;

	bool isSolid(int x, int y) const;

public:
	TileMap();

	// The sprite points at this object's own texture, so a copy would draw with the wrong one
	TileMap(const TileMap&) = delete;
	TileMap& operator=(const TileMap&) = delete;

	void loadFromFile(const std::string& mapPath, const std::string& tilesetPath, float scale);

	//Accessors
	sf::Vector2f getSize() const;       // whole map, in pixels
	sf::Vector2f getSpawnPoint() const; // where 'P' was, in pixels

	//Functions
	bool collides(const sf::FloatRect& box) const;
	void render(sf::RenderTarget& target);
};

#endif
