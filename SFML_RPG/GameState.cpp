#include "GameState.h"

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
	this->player = new Player(0, 0, this->textures["PLAYER_SHEET"]);
}

void GameState::initTestBlock()
{
	this->testBlock.setSize({ 64.f, 64.f });
	this->testBlock.setPosition({ 400.f, 300.f });
	this->testBlock.setFillColor(sf::Color(90, 90, 110));
}

//Constructors and Destructors
GameState::GameState(sf::RenderWindow* window, std::map<std::string, int>* supportedKeys, std::stack<State*>* states) : State(window, supportedKeys, states)
{
	this->initKeybinds();
	this->initTextures();
	this->initPlayers();
	this->initTestBlock();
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
	this->player->move(dt, direction.x, direction.y);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("CLOSE"))))
		this->endState();
}

void GameState::update(const float& dt)
{
	this->updateMousePositions();
	this->updateInput(dt);

	this->player->update(dt);

	//Hitbox test: the block turns red while the player's hitbox overlaps it
	if (this->player->intersects(this->testBlock.getGlobalBounds()))
		this->testBlock.setFillColor(sf::Color(200, 60, 60));
	else
		this->testBlock.setFillColor(sf::Color(90, 90, 110));
}

void GameState::render(sf::RenderTarget* target)
{
	if (!target)
		target = this->window;

	target->draw(this->testBlock);
	this->player->render(target);

	
}
