#include "AnimationComponent.h"

// ---------- Animation (one row of the sheet) ----------

AnimationComponent::Animation::Animation(sf::Sprite& sprite, float timePerFrame,
	int startFrameX, int startFrameY, int frameCount, int width, int height)
	: sprite(sprite),
	timePerFrame(timePerFrame),
	timer(0.f),
	width(width),
	startRect({ startFrameX * width, startFrameY * height }, { width, height }),
	currentRect(startRect),
	endX((startFrameX + frameCount - 1) * width)
{
}

void AnimationComponent::Animation::play(const float& dt)
{
	this->timer += dt;

	// Time for the next frame?
	if (this->timer >= this->timePerFrame)
	{
		this->timer -= this->timePerFrame;

		if (this->currentRect.position.x < this->endX)
			this->currentRect.position.x += this->width;            // step one frame right
		else
			this->currentRect.position.x = this->startRect.position.x; // loop back to the first frame
	}

	this->sprite.setTextureRect(this->currentRect);
}

void AnimationComponent::Animation::reset()
{
	this->timer = 0.f;
	this->currentRect = this->startRect;
}

// ---------- AnimationComponent ----------

AnimationComponent::AnimationComponent(sf::Sprite& sprite)
	: sprite(sprite)
{
}

void AnimationComponent::addAnimation(const std::string& key, float timePerFrame,
	int startFrameX, int startFrameY, int frameCount, int width, int height)
{
	this->animations[key] = std::make_unique<Animation>(
		this->sprite, timePerFrame, startFrameX, startFrameY, frameCount, width, height);
}

void AnimationComponent::play(const std::string& key, const float& dt)
{
	auto it = this->animations.find(key);
	if (it == this->animations.end())
		return; // unknown key: do nothing instead of crashing

	// Switching to a different animation starts it from its first frame
	if (key != this->lastAnimation)
	{
		it->second->reset();
		this->lastAnimation = key;
	}

	it->second->play(dt);
}
