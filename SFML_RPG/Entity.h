#ifndef ENTITY_H
#define ENTITY_H

#include "MovementComponent.h"
#include "AnimationComponent.h"

class Entity
{
protected:
	// SFML 3 needs a texture to construct a sprite, so start with an empty one
	sf::Texture defaultTexture;
	sf::Sprite sprite{ defaultTexture };

	// unique_ptr deletes the components automatically when the Entity is destroyed
	std::unique_ptr<MovementComponent> movementComponent;
	std::unique_ptr<AnimationComponent> animationComponent;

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

	//Functions
	virtual void setPosition(const float x, const float y);
	virtual void move(const float& dt, const float x, const float y);
	virtual void update(const float& dt);
	virtual void render(sf::RenderTarget* target);
};

#endif
