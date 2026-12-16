#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
class Player :
    public Entity
{
private:
	//Variables
	bool sprinting;
	std::string facing; // "DOWN", "UP", "LEFT" or "RIGHT": the last direction moved

    //Initializer functions
	void initAnimations();

	//Update helpers
	void updateAnimation(const float& dt);

public:
    Player(float x, float y, sf::Texture& textureSheet);
    virtual ~Player();

	//Modifiers
	void setSprinting(const bool sprinting);

	//Functions
	void update(const float& dt) override;
};

#endif
