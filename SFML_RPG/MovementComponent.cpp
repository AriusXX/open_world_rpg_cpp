#include "MovementComponent.h"

MovementComponent::MovementComponent(sf::Sprite& sprite, float maxVelocity): sprite(sprite), maxVelocity(maxVelocity), speedMultiplier(1.f)
{

}

MovementComponent::~MovementComponent()
{
}

const sf::Vector2f& MovementComponent::getVelocity() const
{
	return this->velocity;
}


//Modifiers
void MovementComponent::setSpeedMultiplier(const float multiplier)
{
	this->speedMultiplier = multiplier;
}


//Functions
void MovementComponent::move(const float dir_x, const float dir_y, const float dt)
{
	const float speed = this->maxVelocity * this->speedMultiplier;

	this->velocity.x = speed * dir_x;
	this->velocity.y = speed * dir_y;

	this->sprite.move(this->velocity * dt); //Uses velocity
}

void MovementComponent::update(const float& dt)
{
}
