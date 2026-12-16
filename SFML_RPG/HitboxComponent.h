#ifndef HITBOXCOMPONENT_H
#define HITBOXCOMPONENT_H

#include "SFML/Graphics.hpp"

/*
	An invisible rectangle that follows a sprite and is used for collisions.

	It doesn't have to match the whole sprite: for a top-down game it usually
	covers just the lower body/feet, so the player can walk "behind" the top
	of things. The offset is measured from the sprite's top-left corner,
	in screen pixels (after scaling).
*/
class HitboxComponent
{
private:
	sf::Sprite& sprite;
	sf::RectangleShape hitbox;
	sf::Vector2f offset;

public:
	HitboxComponent(sf::Sprite& sprite,
		float offsetX, float offsetY, float width, float height);

	//Accessors
	sf::FloatRect getGlobalBounds() const;

	//Functions
	bool intersects(const sf::FloatRect& other) const;
	void update();
	void render(sf::RenderTarget& target);
};

#endif
