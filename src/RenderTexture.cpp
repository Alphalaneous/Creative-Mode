#include "RenderTexture.hpp"

using namespace geode::prelude;

RenderTexture::RenderTexture(unsigned int width, unsigned int height) 
{
	m_renderTexture = cocos2d::CCRenderTexture::create(width, height);
	m_renderTexture->retain();
}

RenderTexture::~RenderTexture() {
	if (m_renderTexture) m_renderTexture->release();
}

void RenderTexture::begin() {
	m_renderTexture->begin();
}

void RenderTexture::end() {
	m_renderTexture->end();
}

void RenderTexture::capture(CCNode* node) {
	this->begin();
	node->visit();
	this->end();
}

CCSprite* RenderTexture::getSprite(){
	return m_renderTexture->getSprite();
}

CCTexture2D* RenderTexture::getTexture() {
	return m_renderTexture->getSprite()->getTexture();
}

std::shared_ptr<RenderTexture::Sprite> RenderTexture::intoManagedSprite() {
	return std::make_shared<Sprite>(m_renderTexture);
}

RenderTexture::Sprite::Sprite(CCRenderTexture* rt) : renderTexture(rt) {
	sprite = rt->getSprite();
	sprite->retain();
	rt->retain();
}
RenderTexture::Sprite::~Sprite() {
	// let CCRenderTexture delete the texture
	renderTexture->release();
}