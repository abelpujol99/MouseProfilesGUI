#pragma once
#include <memory>

#include "UI/Elements/Base/DrawableComponent.h"

#include "glad/glad.h"

class Texture : public DrawableComponent
{
public:

    Texture(const char* fileName);

    Texture(const Texture& other);

    ~Texture() override = default;

    [[nodiscard]] std::unique_ptr<Texture> Clone() const;

    void Draw(ImDrawList* drawList) override;

private:

    GLuint _texture;

    GLuint LoadTexture(const char* fileName);
};
