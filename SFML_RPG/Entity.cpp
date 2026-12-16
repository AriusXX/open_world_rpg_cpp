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

void Entity::createHitboxComponent(float offsetX, float offsetY, float width, float height)
{
	this->hitboxComponent = std::make_unique<HitboxComponent>(this->sprite, offsetX, offsetY, width, height);
}


//Accessors
bool Entity::intersects(const sf::FloatRect& other) const
{
	// An entity without a hitbox can't collide with anything
	return this->hitboxComponent && this->hitboxComponent->intersects(other);
}


//Functions
void Entity::setPosition(const float x, const float y)
{
	this->sprite.setPosition({ x, y });

	if (this->hitboxComponent)
		this->hitboxComponent->update();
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

#ifdef _DEBUG
	// Visual Studio defines _DEBUG in Debug builds only, so hitbox outlines
	// show while you develop and disappear in Release builds.
	if (this->hitboxComponent)
		this->hitboxComponent->render(*target);
#endif
}
