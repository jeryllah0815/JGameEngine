#pragma once
#include <span>

#include "Core/base.h"
#include "Core/Window.h"

#include "Graphics/DrawCommand.h"
#include "Graphics/Texture2D.h"
#include "Graphics/Material.h"

namespace Core
{
    class Texture2D;
    struct ImageData;
    class Mesh;
    struct MeshData;
    struct RenderFrameData;
    class Material;
    class UIRenderer;
    
    class GraphicsContext
    {
    public:
        virtual ~GraphicsContext() = default;

        virtual void Init(Window* window) = 0;
        virtual void RenderFrame(const std::span<const DrawCommand> draws, const RenderFrameData& frameData) = 0;
        virtual void WaitIdle() = 0;
        virtual void Shutdown() = 0;
        virtual void RequestResize() = 0;
        virtual void RequestSceneResize(uint32_t width, uint32_t height) = 0;
        virtual void ApplyPendingSceneResize() = 0;
        virtual void InitUI() = 0;
        virtual void ShutdownUI() = 0;
        
        virtual Unique<Texture2D> CreateTexture2D(
            const ImageData& imageData,
            TextureColorSpace colorSpace = TextureColorSpace::SRGB) = 0;
        virtual Unique<Mesh> CreateMesh(const MeshData& meshData) = 0;
        virtual Unique<Material> CreateMaterial(
            const Texture2D& texture, 
            const Texture2D& normalTexture,
            const MaterialProperties& properties = {}) = 0;
        virtual const Texture2D& GetSceneColorTexture() const = 0;
        virtual UIRenderer& GetUIRenderer() = 0;
        
        static Unique<GraphicsContext> Create();
    };
}