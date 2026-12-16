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

class MovementComponent
{
private:
	sf::Sprite& sprite;

	float maxVelocity;
	float speedMultiplier; // 1 = normal speed, >1 = faster (sprint)

	sf::Vector2f velocity;
	sf::Vector2f acceleration;
	sf::Vector2f deceleration;

	//Intializer functions


public:
	MovementComponent(sf::Sprite& sprite, float maxVelocity);
	virtual ~MovementComponent();

	//Accessors
	const sf::Vector2f& getVelocity() const;

	//Modifiers
	void setSpeedMultiplier(const float multiplier);

	//Functions
	void move(const float dir_x, const float dir_y, const float dt);
	void update(const float& dt);
};

#endif 