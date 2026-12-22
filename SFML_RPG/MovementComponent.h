#ifndef MOVEMENTCOMPONENT_H
#define MOVEMENTCOMPONENT_H

#include <iostream>
#include <ctime>
#include <cstdlib>

#include <fstream>
#include <sstream>
#include <vector>
#include <stack>
#include <map>
#include <memory>
#include <cmath>

#include "SFML\System.hpp"
#include "SFML\Window.hpp"
#include "SFML\Graphics.hpp"
#include "SFML\Audio.hpp"
#include "SFML\Network.hpp"

/*
	Works out how fast an entity wants to move (its velocity).
	It doesn't move anything itself: GameState applies the velocity and
	checks it against the tile map, so walls can stop it.
*/
class MovementComponent
{
private:
	float maxVelocity;
	float speedMultiplier; // 1 = normal speed, >1 = faster (sprint)

	sf::Vector2f velocity;

public:
	explicit MovementComponent(float maxVelocity);
	virtual ~MovementComponent();

	//Accessors
	const sf::Vector2f& getVelocity() const;

	//Modifiers
	void setSpeedMultiplier(const float multiplier);

	//Functions
	void setDirection(const float dir_x, const float dir_y);
	void update(const float& dt);
};

#endif 
