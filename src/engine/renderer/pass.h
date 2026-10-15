#pragma once

#include <medusa/renderer/pass.h>
#include <medusa/renderer/renderable.h>


namespace medusa
{
    class Pass : public IPass
    {
    public:
        Pass(std::shared_ptr<IShader> shader);
        virtual ~Pass();

        bool render() override;

        const inline std::shared_ptr<IShader> shader() override { return _shader; }

    protected:
        // Logs a warning for each shader input the descriptor does not provide.
        // Returns true if every input is provided.
        bool validate(const std::shared_ptr<IDescriptor>& descriptor) const;

    private:
        std::shared_ptr<IShader> _shader;
    };

}
