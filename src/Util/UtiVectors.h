#pragma once
namespace gs {
	typedef char byte;

    // vec2b
    struct vec2b {
        char x;
        char y;

        vec2b() : x(0), y(0) {}

        vec2b(char xVal, char yVal) : x(xVal), y(yVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec3b
    struct vec3b {
        char x;
        char y;
        char z;

        vec3b() : x(0), y(0), z(0) {}

        vec3b(char xVal, char yVal, char zVal) : x(xVal), y(yVal), z(zVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec4b
    struct vec4b {
        char x;
        char y;
        char z;
        char w;

        vec4b() : x(0), y(0), z(0), w(0) {}

        vec4b(char xVal, char yVal, char zVal, char wVal) : x(xVal), y(yVal), z(zVal), w(wVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else if (index == 3)
                return w;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec2i
    struct vec2i {
        int x;
        int y;

        vec2i() : x(0), y(0) {}

        vec2i(int xVal, int yVal) : x(xVal), y(yVal) {}

        int& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec3i
    struct vec3i {
        int x;
        int y;
        int z;

        vec3i() : x(0), y(0), z(0) {}

        vec3i(int xVal, int yVal, int zVal) : x(xVal), y(yVal), z(zVal) {}

        int& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec4i
    struct vec4i {
        int x;
        int y;
        int z;
        int w;

        vec4i() : x(0), y(0), z(0), w(0) {}

        vec4i(int xVal, int yVal, int zVal, int wVal) : x(xVal), y(yVal), z(zVal), w(wVal) {}

        int& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else if (index == 3)
                return w;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec2f
    struct vec2f {
        float x;
        float y;

        vec2f() : x(0.0f), y(0.0f) {}

        vec2f(float xVal, float yVal) : x(xVal), y(yVal) {}

        float& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec3f
    struct vec3f {
        float x;
        float y;
        float z;

        vec3f() : x(0.0f), y(0.0f), z(0.0f) {}

        vec3f(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}

        float& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec4f
    struct vec4f {
        float x;
        float y;
        float z;
        float w;

        vec4f() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

        vec4f(float xVal, float yVal, float zVal, float wVal) : x(xVal), y(yVal), z(zVal), w(wVal) {}

        float& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else if (index == 3)
                return w;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec2d
    struct vec2d {
        double x;
        double y;

        vec2d() : x(0.0), y(0.0) {}

        vec2d(double xVal, double yVal) : x(xVal), y(yVal) {}

        double& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec3d
    struct vec3d {
        double x;
        double y;
        double z;

        vec3d() : x(0.0), y(0.0), z(0.0) {}

        vec3d(double xVal, double yVal, double zVal) : x(xVal), y(yVal), z(zVal) {}

        double& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec4d
    struct vec4d {
        double x;
        double y;
        double z;
        double w;

        vec4d() : x(0.0), y(0.0), z(0.0), w(0.0) {}

        vec4d(double xVal, double yVal, double zVal, double wVal) : x(xVal), y(yVal), z(zVal), w(wVal) {}

        double& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else if (index == 3)
                return w;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec2c
    struct vec2c {
        char x;
        char y;

        vec2c() : x('\0'), y('\0') {}

        vec2c(char xVal, char yVal) : x(xVal), y(yVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec3c
    struct vec3c {
        char x;
        char y;
        char z;

        vec3c() : x('\0'), y('\0'), z('\0') {}

        vec3c(char xVal, char yVal, char zVal) : x(xVal), y(yVal), z(zVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

    // vec4c
    struct vec4c {
        char x;
        char y;
        char z;
        char w;

        vec4c() : x('\0'), y('\0'), z('\0'), w('\0') {}

        vec4c(char xVal, char yVal, char zVal, char wVal) : x(xVal), y(yVal), z(zVal), w(wVal) {}

        char& operator[](int index) {
            if (index == 0)
                return x;
            else if (index == 1)
                return y;
            else if (index == 2)
                return z;
            else if (index == 3)
                return w;
            else
                throw std::out_of_range("Index out of range\n");
        }
    };

}
