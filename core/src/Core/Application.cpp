#include "pch.h"
#include "Application.h"
#include "SDL3/SDL.h"

#include <cmath>
#include <array>
#include <algorithm>
#include <format>

#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"

#include "Input.h"

#include "Math/MatrixFunctions.h"

#include "Graphics/Renderer.h"
#include "Graphics/RenderFrameData.h"
#include "Graphics/PrimitiveMeshes.h"
#include "Graphics/ImageLoader.h"
#include "Graphics/DrawCommand.h"
#include "Graphics/MeshLoader.h"
#include "Graphics/MeshProcessing.h"

namespace Core {
    
    Application* Application::s_Instance = nullptr;

    Application::Application(const std::string& name, CommandLineArgs args)
        : m_CommandLineArgs(args)
        , m_name(name)
    {
        Logger::Init();
        if (s_Instance) 
        {
            ENGINE_LOG_ERROR("Application already exists!");
            exit(1);
        }
        s_Instance = this;
    }

    Application::~Application() 
    {
        s_Instance = nullptr;
    }

    void Application::Init() 
    {
        Renderer::SetAPI(RendererAPI::Vulkan);

        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            ENGINE_CORE_ASSERT(false, std::format("Failed to initialize SDL: {0}", SDL_GetError()).c_str());
        }

        m_EventDispatcher = CreateUnique<EventDispatcher>();
        m_Window = CreateUnique<Window>(WindowProps(m_name.c_str(), 1280, 720), m_EventDispatcher.get());

        m_GraphicsContext = GraphicsContext::Create();
        if (m_GraphicsContext)
            m_GraphicsContext->Init(m_Window.get());

        m_EventDispatcher->Subscribe(EventType::WindowClose, [this](Event& e) { OnWindowClose(e); });

        m_AnimStartTime = std::chrono::steady_clock::now();
        
        ImageData flatNormalData{};
        flatNormalData.Width = 1;
        flatNormalData.Height = 1;
        flatNormalData.Pixels = {128, 128, 255, 255};
        m_FlatNormalTexture = m_GraphicsContext->CreateTexture2D(
            flatNormalData,
            TextureColorSpace::Linear);

        MeshData meshData = MeshLoader::LoadOBJ("assets/models/horse.obj");
        MeshProcessing::GenerateTangents(meshData);
        m_TestMesh = m_GraphicsContext->CreateMesh(meshData);

        const auto imageData = ImageLoader::LoadRGBA8("assets/textures/Horse.tga");
        m_TestTexture = m_GraphicsContext->CreateTexture2D(imageData);
        const auto normalImageData = ImageLoader::LoadRGBA8("assets/textures/Horse_NP.tga");
        m_TestNormalTexture = m_GraphicsContext->CreateTexture2D(normalImageData, TextureColorSpace::Linear);
        MaterialProperties horseProperties{};
        horseProperties.SpecularStrength = 0.15f;
        horseProperties.Shininess = 16.0f;
        horseProperties.NormalStrength = 1.0f;
        m_TestMaterial = m_GraphicsContext->CreateMaterial(*m_TestTexture, *m_TestNormalTexture, horseProperties);
                  
        MeshData primitiveCube = PrimitiveMeshes::CreateCube();
        MeshProcessing::GenerateTangents(primitiveCube);
        m_TestMesh2 = m_GraphicsContext->CreateMesh(primitiveCube);

        const auto imageData2 = ImageLoader::LoadRGBA8("assets/textures/cat2.jpg");
        m_TestTexture2 = m_GraphicsContext->CreateTexture2D(imageData2);
        MaterialProperties cubeProperties{};
        cubeProperties.SpecularStrength = 0.8f;
        cubeProperties.Shininess = 64.0f;

        MaterialProperties comparisonProperties = horseProperties;
        comparisonProperties.NormalStrength = 2.0f;

        m_TestMaterial2 = m_GraphicsContext->CreateMaterial(*m_TestTexture, *m_TestNormalTexture, comparisonProperties);
            
        m_Camera.SetView(
            Math::Vec3{1.5f, 1.0f, 3.5f},
            Math::Vec3{0.0f},
            Math::Vec3{0.0f, 1.0f, 0.0f});

        m_CameraController = CreateUnique<FreeCameraController>(
            *m_Window,
            *m_EventDispatcher);
    }

    void Application::Run()
     {
        ENGINE_LOG_INFO("Application is running!");

        //Temporary event loop
        isRunning = true;
        auto previousFrameTime = std::chrono::steady_clock::now();
        while (isRunning) 
        {
            Input::BeginFrame();
            SDL_Window* window = m_Window->GetSDLWindow();

            if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
            {
                SDL_Event event{};

                if (SDL_WaitEventTimeout(&event, 100))
                    HandleEvent(event);
            }

            HandleEvent();
           
            const auto currentFrameTime = std::chrono::steady_clock::now();
            const float elapsedSeconds = std::chrono::duration<float>(currentFrameTime - previousFrameTime).count();
            previousFrameTime = currentFrameTime;
            m_DeltaTimeSeconds = std::clamp(elapsedSeconds, 0.0f, 0.1f);

            if (!isRunning)
                break;
        
            if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
                continue;

            Update(m_DeltaTimeSeconds);
            DrawFrame();
        }
        
        m_GraphicsContext->WaitIdle();

        m_TestMaterial2.reset();
        m_TestMaterial.reset();

        m_TestTexture2.reset();
        m_TestTexture.reset();
        m_TestNormalTexture.reset();
        m_FlatNormalTexture.reset();

        m_TestMesh.reset();
        m_TestMesh2.reset();
        
        m_GraphicsContext.reset();
        
        m_CameraController.reset();

        m_Window.reset();
        SDL_Quit();
    }

    void Application::HandleEvent() 
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
            HandleEvent(event);
    }

    void Application::HandleEvent(const SDL_Event& event)
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
            {
                Application::DispatchEvent<Core::Event>(EventType::WindowClose);
                break;
            }
            case SDL_EVENT_KEY_DOWN:
            {
                Input::UpdateKeyState(event.key.scancode, true);
                Application::DispatchEvent<KeyPressedEvent>(event.key.scancode, event.key.repeat);
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                Input::UpdateKeyState(event.key.scancode, false);
                Application::DispatchEvent<KeyReleasedEvent>(event.key.scancode);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
                Input::UpdateMouseButtonState(event.button.button, true);
                Application::DispatchEvent<MouseButtonPressedEvent>(event.button.button);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            {
                Input::UpdateMouseButtonState(event.button.button, false);
                Application::DispatchEvent<MouseButtonReleasedEvent>(event.button.button); 
                break;
            }
            case SDL_EVENT_MOUSE_MOTION:
            {
                Input::UpdateMousePosition(event.motion.x, event.motion.y);    
                Input::AccumulateMouseDelta(event.motion.xrel, event.motion.yrel);
                break;
            } 
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            {
                if (m_GraphicsContext)
                    m_GraphicsContext->RequestResize();
                break;
            }
            case SDL_EVENT_WINDOW_FOCUS_LOST:
            {
                Input::ResetPressedState();
                Application::DispatchEvent<Core::Event>(EventType::WindowLostFocus);
                break;
            }
        }
    }

    void Application::Update(float deltaTimeSeconds)
    {
        const auto flags =
        SDL_GetWindowFlags(m_Window->GetSDLWindow());

        if (flags & SDL_WINDOW_INPUT_FOCUS)
        {
            m_CameraController->Update(
                m_Camera,
                deltaTimeSeconds);
        }
    }

    void Application::DrawFrame()
    {
        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(
            m_Window->GetSDLWindow(),
            &width,
            &height);

        ENGINE_CORE_ASSERT(
            gotSize,
            "Failed to query window pixel size!");

        if (width <= 0 || height <= 0)
            return;

        const float aspectRatio =
            static_cast<float>(width) /
            static_cast<float>(height);

        m_Camera.SetPerspective(
            Math::ToRadians(45.0f),
            aspectRatio,
            0.1f, 10.0f);
        
        const auto now = std::chrono::steady_clock::now();

        const double elapsedSeconds =
            std::chrono::duration<double>(
                now - m_AnimStartTime).count();

        constexpr double rotationDegreesPerSecond = 90.0;

        RenderFrameData frameData{};

        frameData.View = m_Camera.GetView();
        frameData.Projection = m_Camera.GetProjection();
        frameData.CameraPosition = m_Camera.GetPosition();

        const float angleDegrees = static_cast<float>(
            std::fmod(
                elapsedSeconds * rotationDegreesPerSecond,
                360.0));
        
        const float angle = Math::ToRadians(angleDegrees);
        const Math::Mat4 centerToOrigin =
        Math::CreateTranslation(
            Math::Vec3{0.0f, -121.3844f, -2.9554f});

        const Math::Mat4 scale =
            Math::CreateScale(Math::Vec3{0.005f});

        const std::array<DrawCommand, 2> draws = {{
            {
                m_TestMesh.get(),
                m_TestMaterial.get(),
                Math::CreateTranslation(Math::Vec3{-2.0f, 0.0f, 0.0f}) * 
                Math::CreateRotationY(angle) * 
                scale * centerToOrigin
            },
            {
                m_TestMesh.get(),
                m_TestMaterial2.get(),
                Math::CreateTranslation(Math::Vec3{1.0f, 0.0f, 0.0f}) *
                Math::CreateRotationY(angle) *
                scale * centerToOrigin
            }
        }};

        m_GraphicsContext->RenderFrame(draws, frameData);
    }

    void Application::OnWindowClose(Event& event) 
    {
        isRunning = false;
    }

    template <typename T, typename... Args>
    T Application::DispatchEvent(Args&&... args)
    {
        T event(std::forward<Args>(args)...);
        s_Instance->m_EventDispatcher->Dispatch(event);
        return event;
    }
}