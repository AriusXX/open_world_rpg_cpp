#include "Entity.h"

Entity::Entity()
{
}

Entity::~Entity()
{
	// Nothing to delete by hand: the unique_ptrs clean up the components
}

//Component functions
void Entity::setTexture(sf::Texture& texture)
{
	this->sprite.setTexture(texture, true);
}

void Entity::createMovementComponent(const float maxVelocity)
{
	this->movementComponent = std::make_unique<MovementComponent>(this->sprite, maxVelocity);
}

void Entity::createAnimationComponent()
{
	this->animationComponent = std::make_unique<AnimationComponent>(this->sprite);
}


//Functions
void Entity::setPosition(const float x, const float y)
{
	this->sprite.setPosition({ x, y });
}

void Entity::move(const float& dt, const float dir_x, const float dir_y)
{
	if (this->movementComponent)
	{
		this->movementComponent->move(dir_x, dir_y, dt); //Sets velocity
	}
}

void Entity::update(const float& dt)
{
}

void Entity::render(sf::RenderTarget* target)
{
	target->draw(this->sprite);
}
