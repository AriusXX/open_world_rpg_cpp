#include "TileMap.h"

#include <cmath>
#include <fstream>
#include <algorithm>

const std::vector<TileMap::TileType> TileMap::TILE_TYPES = {
	// symbol  column  solid
	{ '.',     0,      false },  // grass
	{ ',',     1,      false },  // flowers
	{ '=',     2,      false },  // dirt path
	{ '#',     3,      true  },  // stone wall
	{ '~',     4,      true  },  // water
};

TileMap::TileMap()
	: width(0), height(0), tileSize(0.f)
{
}

void TileMap::loadFromFile(const std::string& mapPath, const std::string& tilesetPath, float scale)
{
	if (!this->tileset.loadFromFile(tilesetPath))
		throw "ERROR::TILEMAP::FAILED TO LOAD TILESET";

	this->tileset.setSmooth(false); // keep pixel art sharp
	this->tileSprite.setTexture(this->tileset, true);
	this->tileSprite.setScale({ scale, scale });
	this->tileSize = SHEET_TILE_SIZE * scale;

	std::ifstream ifs(mapPath);
	if (!ifs.is_open())
		throw "ERROR::TILEMAP::FAILED TO OPEN MAP FILE";

	this->tiles.clear();
	this->width = 0;
	this->height = 0;

	std::string line;
	while (std::getline(ifs, line))
	{
		// Files saved on Windows can leave a '\r' at the end of each line
		if (!line.empty() && line.back() == '\r')
			line.pop_back();
		if (line.empty())
			continue;

		if (this->width == 0)
			this->width = static_cast<int>(line.size());
		else if (static_cast<int>(line.size()) != this->width)
			throw "ERROR::TILEMAP::EVERY ROW OF THE MAP MUST BE THE SAME WIDTH";

		for (int x = 0; x < this->width; ++x)
		{
			char symbol = line[x];

			// The player start is a grass tile that also records the spawn position
			if (symbol == 'P')
			{
				this->spawnPoint = { x * this->tileSize, this->height * this->tileSize };
				symbol = '.';
			}

			auto type = std::find_if(TILE_TYPES.begin(), TILE_TYPES.end(),
				[symbol](const TileType& t) { return t.symbol == symbol; });

			if (type == TILE_TYPES.end())
				throw "ERROR::TILEMAP::UNKNOWN CHARACTER IN MAP FILE";

			this->tiles.push_back(static_cast<int>(type - TILE_TYPES.begin()));
		}

		++this->height;
	}
}


//Accessors
sf::Vector2f TileMap::getSize() const
{
	return { this->width * this->tileSize, this->height * this->tileSize };
}

sf::Vector2f TileMap::getSpawnPoint() const
{
	return this->spawnPoint;
}


//Functions
bool TileMap::isSolid(int x, int y) const
{
	// Outside the map counts as a wall, so nothing can walk off the edge
	if (x < 0 || y < 0 || x >= this->width || y >= this->height)
		return true;

	return TILE_TYPES[this->tiles[y * this->width + x]].solid;
}

bool TileMap::collides(const sf::FloatRect& box) const
{
	// Which tiles does the box touch? Convert its edges from pixels to tile coordinates.
	// (The tiny 0.01 keeps a box that ends exactly on a tile edge from counting the next tile.)
	const int left   = static_cast<int>(std::floor(box.position.x / this->tileSize));
	const int right  = static_cast<int>(std::floor((box.position.x + box.size.x - 0.01f) / this->tileSize));
	const int top    = static_cast<int>(std::floor(box.position.y / this->tileSize));
	const int bottom = static_cast<int>(std::floor((box.position.y + box.size.y - 0.01f) / this->tileSize));

	for (int y = top; y <= bottom; ++y)
		for (int x = left; x <= right; ++x)
			if (this->isSolid(x, y))
				return true;

	return false;
}

void TileMap::render(sf::RenderTarget& target)
{
	// Only draw the tiles the camera can see
	const sf::View& view = target.getView();
	const sf::Vector2f viewTopLeft = view.getCenter() - view.getSize() / 2.f;

	const int firstX = std::max(0, static_cast<int>(viewTopLeft.x / this->tileSize));
	const int firstY = std::max(0, static_cast<int>(viewTopLeft.y / this->tileSize));
	const int lastX  = std::min(this->width - 1,  static_cast<int>((viewTopLeft.x + view.getSize().x) / this->tileSize));
	const int lastY  = std::min(this->height - 1, static_cast<int>((viewTopLeft.y + view.getSize().y) / this->tileSize));

	for (int y = firstY; y <= lastY; ++y)
	{
		for (int x = firstX; x <= lastX; ++x)
		{
			const TileType& type = TILE_TYPES[this->tiles[y * this->width + x]];

			this->tileSprite.setTextureRect({ { type.sheetColumn * SHEET_TILE_SIZE, 0 }, { SHEET_TILE_SIZE, SHEET_TILE_SIZE } });
			this->tileSprite.setPosition({ x * this->tileSize, y * this->tileSize });
			target.draw(this->tileSprite);
		}
	}
}
