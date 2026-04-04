// MIT License
// 
// Copyright (c) 2024 mat
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
#pragma once

#include <Geode/Geode.hpp>
#include <memory>

class RenderTexture {
	cocos2d::CCRenderTexture* m_renderTexture = nullptr;
public:
	RenderTexture(unsigned int width, unsigned int height);
	~RenderTexture();

	// begin, visit, end a node
	void capture(cocos2d::CCNode* node);

	void begin();
	void end();

	cocos2d::CCSprite* getSprite();
	cocos2d::CCTexture2D* getTexture();

	class Sprite;

	// creates a CCSprite from this texture, while keeping the texture alive. this class should not be used after this,
	// use return->render instead
	std::shared_ptr<Sprite> intoManagedSprite();
};

class RenderTexture::Sprite {
	Sprite(const Sprite&) = delete;
	Sprite& operator=(const Sprite&) = delete;
public:
	Sprite(cocos2d::CCRenderTexture* rt);
	~Sprite();

	// these two must live together since they both share an opengl texture
	// and thus both will try to delete it

	geode::Ref<cocos2d::CCSprite> sprite;
	cocos2d::CCRenderTexture* renderTexture;
};