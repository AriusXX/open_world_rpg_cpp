#include "HitboxComponent.h"

HitboxComponent::HitboxComponent(sf::Sprite& sprite,
	float offsetX, float offsetY, float width, float height)
	: sprite(sprite), offset(offsetX, offsetY)
{
	this->hitbox.setSize({ width, height });
	this->hitbox.setFillColor(sf::Color::Transparent);
	this->hitbox.setOutlineThickness(-1.f);           // negative = drawn on the inside edge
	this->hitbox.setOutlineColor(sf::Color::Green);

	this->update();
}

//Accessors
sf::FloatRect HitboxComponent::getGlobalBounds() const
{
	return this->hitbox.getGlobalBounds();
}

//Functions
bool HitboxComponent::intersects(const sf::FloatRect& other) const
{
	// SFML 3: findIntersection returns the overlap area, or nothing (std::nullopt)
	return this->getGlobalBounds().findIntersection(other).has_value();
}

void HitboxComponent::update()
{
	// Stick to the sprite: same position, shifted by the offset
	this->hitbox.setPosition(this->sprite.getPosition() + this->offset);
}

void HitboxComponent::render(sf::RenderTarget& target)
{
	target.draw(this->hitbox);
}
