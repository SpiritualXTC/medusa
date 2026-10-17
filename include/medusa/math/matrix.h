#pragma once

#include <medusa/medusa.h>
#include <medusa/math.h>

namespace medusa
{
    class IMatrix
    {
    public:
        IMatrix() {}
        virtual ~IMatrix() {}

        // Get the Matrix
        inline const glm::mat4& matrix()
        {
            if (_dirty)
            {
                _matrix = calculate();
                _dirty = false;
            }

            return _matrix;
        }


        IMatrix& identity()
        {
            _matrix = glm::identity<glm::mat4>();

            return *this;
        }



        operator std::string()
        {
            auto m = matrix();

            auto f = std::format("[\n\t{:4f}\t{:4f}\t{:4f}\t{:4f}\n\t{:4f}\t{:4f}\t{:4f}\t{:4f}\n\t{:4f}\t{:4f}\t{:4f}\t{:4f}\n\t{:4f}\t{:4f}\t{:4f}\t{:4f}\n]",
                                 m[0][0], m[0][1], m[0][2], m[0][3],
                                 m[1][0], m[1][1], m[1][2], m[1][3],
                                 m[2][0], m[2][1], m[2][2], m[2][3],
                                 m[3][0], m[3][1], m[3][2], m[3][3]);

            return f;
        }

    protected:
        virtual glm::mat4 calculate() = 0;
        inline void mark_dirty() { _dirty = true; }

    private:
        bool _dirty = true;
        glm::mat4 _matrix{ 1.0 };
    };

    /// <summary>
    ///
    /// </summary>
    class Matrix : virtual public IMatrix
    {
    public:
        Matrix() {}
        virtual ~Matrix() {}

        // Position
        const inline glm::vec3& position() const { return _position; }

        inline Matrix& position(const glm::vec3& v)
        {
            _position = { v.x, v.y, v.z };

            mark_dirty();
            return *this;
        }

        inline Matrix& position(float x, float y, float z)
        {
            _position = { x, y, z };

            mark_dirty();
            return *this;
        }


        // Rotation
        const inline float pitch() const { return _rotation.x; }
        const inline float yaw() const { return _rotation.y; }
        const inline float roll() const { return _rotation.z; }

        // Rotate the matrix
        inline Matrix& yaw(float yaw)
        {
            _rotation.y = yaw;

            mark_dirty();
            return *this;
        }
        inline Matrix& pitch(float pitch)
        {
            _rotation.x = pitch;

            mark_dirty();
            return *this;
        }
        inline Matrix& roll(float roll)
        {
            _rotation.z = roll;

            mark_dirty();
            return *this;
        }


    protected:
        // Calculates the Matrix
        glm::mat4 calculate() override
        {
            glm::mat4 matrix(1.0f);

            // Translation
            matrix = glm::translate(matrix, _position);

            // Rotation
            matrix = glm::rotate(matrix, yaw(), glm::vec3(0.0f, 1.0f, 0.0f));
            matrix = glm::rotate(matrix, roll(), glm::vec3(0.0f, 0.0f, 1.0f));
            matrix = glm::rotate(matrix, pitch(), glm::vec3(1.0f, 0.0f, 0.0f));

            // Scale

            return matrix;
        }

    private:
        glm::vec3 _position{ 0.0f, 0.0f, 0.0f };
        glm::vec3 _rotation{ 0.0f, 0.0f, 0.0f };
    };
}
