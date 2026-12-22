#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "State.h"
#include "TileMap.h"

class GameState :
    public State
{
private:
	TileMap tileMap;
	Player* player;
	sf::View view; // the camera

	//Functions
	void initKeybinds();
	void initTextures();
	void initTileMap();
	void initPlayers();
	void initView();

	void updatePlayerMovement(const float& dt);
	void updateView();

public:
	GameState(sf::RenderWindow* window, std::map<std::string, int>* supportedKeys, std::stack<State*>* states);
	virtual ~GameState();

	//Functions
	void updateInput(const float& dt);
	void update(const float& dt);
	void render(sf::RenderTarget* target = NULL);

};

#endif
