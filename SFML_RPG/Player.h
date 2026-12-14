#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
class Player :
    public Entity
{
private:
    //Initializer functions
	void initAnimations();

	//Update helpers
	void updateAnimation(const float& dt);

public:
    Player(float x, float y, sf::Texture& textureSheet);
    virtual ~Player();

	//Functions
	void update(const float& dt) override;
};

#endif
