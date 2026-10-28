#pragma once

#include <medusa/medusa.h>
#include <medusa/engine_fwd.h>
#include <medusa/graphics_fwd.h>

#include <medusa/graphics/containers.h>
#include <medusa/graphics/graphics_pipeline.h>
#include <medusa/graphics/texture.h>


namespace medusa
{
    class IContext
    {
    public:
        IContext() {}
        virtual ~IContext() {}

        virtual std::shared_ptr<IWindow> window() = 0;

        /// <summary>
        ///
        /// </summary>
        /// <returns></returns>
        virtual bool next() = 0;


        /// <summary>
        ///
        /// </summary>
        /// <returns></returns>
        virtual bool present() = 0;


        /// <summary>
        /// Called when the window's drawable area changes, before the views are resized
        /// </summary>
        /// <param name="width">Width in pixels</param>
        /// <param name="height">Height in pixels</param>
        virtual void resize(uint32_t width, uint32_t height) = 0;



        virtual void setClearColour(float r, float g, float b, float a) = 0;
        virtual void setClearDepth(float f) = 0;
        virtual void setClearStencil(int32_t i) = 0;

        /// <summary>
        ///
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="width"></param>
        /// <param name="height"></param>
        virtual void setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;


        /// <summary>
        ///
        /// </summary>
        /// <returns></returns>
        virtual std::shared_ptr<IShader> createShader() = 0;


        /// <summary>
        ///
        /// </summary>
        /// <returns></returns>
        virtual std::shared_ptr<IVertexInput> createVertexInput() = 0;


        /// <summary>
        /// Create a graphics pipeline from a shader, vertex input, pipeline state and topology
        /// </summary>
        /// <param name="desc"></param>
        /// <returns></returns>
        virtual std::shared_ptr<IGraphicsPipeline> createGraphicsPipeline(const GraphicsPipelineDesc& desc) = 0;


        /// <summary>
        /// Create an empty resource set, filled with IResourceSet::setBuffer()
        /// </summary>
        /// <returns></returns>
        virtual std::shared_ptr<IResourceSet> createResourceSet() = 0;



        /// <summary>
        ///
        /// </summary>
        /// <param name="bufferType"></param>
        /// <param name="usage"></param>
        /// <returns></returns>
        virtual std::shared_ptr<IMemory> createMemory(BufferType bufferType, BufferUsage usage) = 0;


        /// <summary>
        ///
        /// </summary>
        /// <typeparam name="S"></typeparam>
        /// <param name="type"></param>
        /// <param name="usage"></param>
        /// <param name="ptr"></param>
        /// <returns></returns>
        template <typename S>
        std::shared_ptr<GenericBuffer<S>> createBuffer(BufferType type, BufferUsage usage, const S* ptr)
        {
            auto memory = createMemory(type, usage);

            return std::make_shared<GenericBuffer<S>>(memory, ptr);
        }


        /// <summary>
        ///
        /// </summary>
        /// <typeparam name="S"></typeparam>
        /// <param name="type"></param>
        /// <param name="usage"></param>
        /// <param name="ptr"></param>
        /// <param name="count"></param>
        /// <returns></returns>
        template <typename S>
        std::shared_ptr<GenericArray<S>> createArray(BufferType type, BufferUsage usage, const S* ptr = nullptr, size_t count = 0)
        {
            auto memory = createMemory(type, usage);

            return std::make_shared<GenericArray<S>>(memory, ptr, count);
        }


        /// <summary>
        ///
        /// </summary>
        /// <typeparam name="S"></typeparam>
        /// <param name="type"></param>
        /// <param name="usage"></param>
        /// <returns></returns>
        template <typename S>
        std::shared_ptr<GenericMap<S>> createMap(BufferType type, BufferUsage usage)
        {
            auto memory = createMemory(type, usage);

            return std::make_shared<GenericMap<S>>(memory);
        }


        /// <summary>
        ///
        /// </summary>
        /// <param name="usage"></param>
        /// <returns></returns>
        template <typename V>
        std::shared_ptr<VertexBuffer<V>> createVertexBuffer(BufferUsage usage)
        {
            return std::make_shared<VertexBuffer<V>>(createMemory(BufferType::Array, usage));
        }


        /// <summary>
        ///
        /// </summary>
        /// <param name="usage"></param>
        /// <returns></returns>
        std::shared_ptr<IndexBuffer> createIndexBuffer(BufferUsage usage)
        {
            return std::make_shared<IndexBuffer>(createMemory(BufferType::ElementArray, usage));
        }


        /// <summary>
        /// Create a 2D texture, registered in the texture table
        /// </summary>
        /// <param name="ptr">Initial data, or nullptr to fill later with ITexture::update()</param>
        /// <param name="width"></param>
        /// <param name="height"></param>
        /// <param name="textureFormat"></param>
        /// <returns></returns>
        virtual std::shared_ptr<ITexture> createTexture(const void* ptr, uint32_t width, uint32_t height, TextureFormat textureFormat) = 0;

    private:
    };
}
