#ifndef ENTITY_H
#define ENTITY_H

#include "MovementComponent.h"
#include "AnimationComponent.h"
#include "HitboxComponent.h"

class Entity
{
protected:
	// SFML 3 needs a texture to construct a sprite, so start with an empty one
	sf::Texture defaultTexture;
	sf::Sprite sprite{ defaultTexture };

	// unique_ptr deletes the components automatically when the Entity is destroyed.
	// Any of them can be missing (nullptr): an entity only gets what it needs.
	std::unique_ptr<MovementComponent> movementComponent;
	std::unique_ptr<AnimationComponent> animationComponent;
	std::unique_ptr<HitboxComponent> hitboxComponent;

public:
	Entity();
	virtual ~Entity();

	// The components hold a reference to this entity's sprite, so a copy would
	// end up moving and animating the original. Copying is turned off.
	Entity(const Entity&) = delete;
	Entity& operator=(const Entity&) = delete;

	//Component functions
	void setTexture(sf::Texture& texture);
	void createMovementComponent(const float maxVelocity);
	void createAnimationComponent();
	void createHitboxComponent(float offsetX, float offsetY, float width, float height);

	//Accessors
	bool intersects(const sf::FloatRect& other) const;
	sf::Vector2f getVelocity() const;
	sf::FloatRect getHitboxBounds() const;
	sf::Vector2f getCenter() const;

	//Functions
	virtual void setPosition(const float x, const float y);
	virtual void setMoveDirection(const float x, const float y);
	virtual void moveBy(const sf::Vector2f& offset);
	virtual void update(const float& dt);
	virtual void render(sf::RenderTarget* target);
};

#endif
