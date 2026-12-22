#include "GameState.h"

#include <algorithm>

//Initializer functions
void GameState::initKeybinds()
{
	std::ifstream ifs("Config/gamestate_keybinds.ini");

	if (ifs.is_open())
	{
		std::string key = "";
		std::string key2 = "";


		while (ifs >> key >> key2)
		{
			this->keybinds[key] = this->supportedKeys->at(key2);
		}
	}

	ifs.close();

}

void GameState::initTextures()
{
	if (!this->textures["PLAYER_SHEET"].loadFromFile("Resources/Images/Sprites/Player/adventurer_sheet.png"))
	{
		throw "ERROR::GAMESTATE::INITTEXTURES::Failed to load adventurer_sheet.png";
	}

	// Pixel art: keep hard pixel edges when the sprite is scaled up (no blurring)
	this->textures["PLAYER_SHEET"].setSmooth(false);
}

void GameState::initPlayers()
{
	const sf::Vector2f spawn = this->tileMap.getSpawnPoint();
	this->player = new Player(spawn.x, spawn.y, this->textures["PLAYER_SHEET"]);
}

void GameState::initTileMap()
{
	// 16x16 tiles drawn at 4x, the same scale as the player
	this->tileMap.loadFromFile("Resources/Maps/level1.txt", "Resources/Images/Tiles/tileset.png", 4.f);
}

void GameState::initView()
{
	// A camera the size of the window; updateView() moves it to follow the player
	this->view.setSize(sf::Vector2f(this->window->getSize()));
	this->updateView();
}

//Constructors and Destructors
GameState::GameState(sf::RenderWindow* window, std::map<std::string, int>* supportedKeys, std::stack<State*>* states) : State(window, supportedKeys, states)
{
	this->initKeybinds();
	this->initTextures();
	this->initTileMap();   // before the player: the map says where the player starts
	this->initPlayers();
	this->initView();      // after the player: the camera centers on them
}

GameState::~GameState()
{
	delete this->player;
}


void GameState::updateInput(const float& dt)
{
	//Build one direction from every movement key that is held
	sf::Vector2f direction(0.f, 0.f);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))))
		direction.x -= 1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))))
		direction.x += 1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_UP"))))
		direction.y -= 1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_DOWN"))))
		direction.y += 1.f;

	//Length 1 in every direction, so diagonals are no longer ~41% faster
	if (direction.x != 0.f || direction.y != 0.f)
		direction = direction.normalized();

	//Sprint while the sprint key is held
	this->player->setSprinting(
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("SPRINT"))));

	//Move every frame, even with no keys held, so velocity drops to zero
	//when you let go and the player switches to the idle animation
	this->player->setMoveDirection(direction.x, direction.y);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("CLOSE"))))
		this->endState();
}

void GameState::updatePlayerMovement(const float& dt)
{
	const sf::Vector2f step = this->player->getVelocity() * dt;

	// Move one axis at a time. If a step would put the hitbox inside a wall,
	// undo that step. Doing X and Y separately lets you slide along a wall
	// while pushing into it diagonally, instead of sticking to it.
	this->player->moveBy({ step.x, 0.f });
	if (this->tileMap.collides(this->player->getHitboxBounds()))
		this->player->moveBy({ -step.x, 0.f });

	this->player->moveBy({ 0.f, step.y });
	if (this->tileMap.collides(this->player->getHitboxBounds()))
		this->player->moveBy({ 0.f, -step.y });
}

void GameState::updateView()
{
	const sf::Vector2f viewSize = this->view.getSize();
	const sf::Vector2f mapSize = this->tileMap.getSize();
	sf::Vector2f center = this->player->getCenter();

	// Keep the camera inside the map so you never see past the edge.
	// (If the map is smaller than the window on an axis, just center it.)
	if (mapSize.x > viewSize.x)
		center.x = std::clamp(center.x, viewSize.x / 2.f, mapSize.x - viewSize.x / 2.f);
	else
		center.x = mapSize.x / 2.f;

	if (mapSize.y > viewSize.y)
		center.y = std::clamp(center.y, viewSize.y / 2.f, mapSize.y - viewSize.y / 2.f);
	else
		center.y = mapSize.y / 2.f;

	// Whole pixels only: a camera between pixels makes pixel art shimmer
	this->view.setCenter({ std::round(center.x), std::round(center.y) });
}

void GameState::update(const float& dt)
{
	this->updateMousePositions();
	this->updateInput(dt);          // read keys -> direction + sprint
	this->updatePlayerMovement(dt); // move, stopping at walls
	this->player->update(dt);       // animation
	this->updateView();             // camera follows
}

void GameState::render(sf::RenderTarget* target)
{
	if (!target)
		target = this->window;

	// Draw the world through the camera...
	target->setView(this->view);
	this->tileMap.render(*target);
	this->player->render(target);

	// ...then put the default view back, so the main menu (and any UI later)
	// draws in normal screen coordinates
	target->setView(target->getDefaultView());
}
