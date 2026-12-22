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
	this->movementComponent = std::make_unique<MovementComponent>(maxVelocity);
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

sf::Vector2f Entity::getVelocity() const
{
	if (this->movementComponent)
		return this->movementComponent->getVelocity();
	return { 0.f, 0.f };
}

sf::FloatRect Entity::getHitboxBounds() const
{
	// No hitbox: fall back to the whole sprite
	if (this->hitboxComponent)
		return this->hitboxComponent->getGlobalBounds();
	return this->sprite.getGlobalBounds();
}

sf::Vector2f Entity::getCenter() const
{
	return this->sprite.getGlobalBounds().getCenter();
}


//Functions
void Entity::setPosition(const float x, const float y)
{
	this->sprite.setPosition({ x, y });

	if (this->hitboxComponent)
		this->hitboxComponent->update();
}

void Entity::setMoveDirection(const float dir_x, const float dir_y)
{
	if (this->movementComponent)
		this->movementComponent->setDirection(dir_x, dir_y); //Sets velocity only
}

void Entity::moveBy(const sf::Vector2f& offset)
{
	this->sprite.move(offset);

	if (this->hitboxComponent)
		this->hitboxComponent->update(); // keep the hitbox on the sprite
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
