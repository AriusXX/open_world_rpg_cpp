#ifndef ANIMATIONCOMPONENT_H
#define ANIMATIONCOMPONENT_H

#include <map>
#include <memory>
#include <string>

#include "SFML/Graphics.hpp"

/*
	Plays frame-by-frame animations from one sprite sheet.

	The sheet is a grid of equal-size frames. Each animation is one row of
	that grid: a start column, a row, and how many frames it runs for.
	Every frame of a row is shown for timePerFrame seconds, then it loops.
*/
class AnimationComponent
{
private:
	// One animation (one row of the sheet). Only AnimationComponent uses it,
	// so it is a private nested class.
	class Animation
	{
	public:
		Animation(sf::Sprite& sprite, float timePerFrame,
			int startFrameX, int startFrameY, int frameCount, int width, int height);

		void play(const float& dt);
		void reset();

	private:
		sf::Sprite& sprite;
		float timePerFrame;
		float timer;
		int width;
		sf::IntRect startRect;   // first frame of the row
		sf::IntRect currentRect; // frame being shown now
		int endX;                // x position (in pixels) of the last frame
	};

	sf::Sprite& sprite;
	std::map<std::string, std::unique_ptr<Animation>> animations;
	std::string lastAnimation;

public:
	explicit AnimationComponent(sf::Sprite& sprite);

	void addAnimation(const std::string& key, float timePerFrame,
		int startFrameX, int startFrameY, int frameCount, int width, int height);

	void play(const std::string& key, const float& dt);
};

#endif
