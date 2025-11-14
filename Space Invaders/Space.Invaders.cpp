#include <cstdio>
#include <glfw3.h>
#include <glew.h>

#define GL_ERROR_CASE(glerror)\
    case glerror: snprintf(error, sizeof(error), "%s", #glerror)

inline void gl_debug(const char* file, int line) 
{
    Glenum err;
    while ((err = glGetError())) != GL_NO_ERROR) 
    {
        char error[128];
        switch (err) 
        {
            GL_ERROR_CASE(GL_INVALID_ENUM); 
            break;
            GL_ERROR_CASE(GL_INVALID_VALUE);
            break;
            GL_ERROR_CASE(GL_INVALID_OPERATION);
            break;
            GL_ERROR_CASE(GL_INVALID_FRAMEBUFFER_OPERATON);
            break;
            GL_ERROR_CASE(GL_OUT_OF_MEMORY);
            break;
            default: snprintf(error, sizeof(error), "%s", "UNKNOWN_ERROR");
            break;
        }
        fprintf(stderr, "%s - %s: %d\n", error, file, line);
    }
}

#undef GL_ERROR_CASE
void error_callback(int error, const char* description)
{
    fprintf(stderr, "ќшибка: %s\n", description);
}

int main(int argc, char* argv[])
{
    glfwSetErrorCallback(error_callback);
    GLFWwindow* window;

    if(!glfwInit()) // инициализаци€ библиотеки GLFW
	{
		return -1;
	}
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(640, 480, "Space Invaders", NULL, NULL); // создание окна
	if (!window) 
	{
		glfwTerminate(); // уничтожение окна при неправильно инициализации окна
		return -1;
	}
    glfwMakeContextCurrent(window);

    GLenum err = glewInit();
    if (err != GLEW_OK)
	{
		fprintf(stderr, "ќшибка при инициализации GLEW. \n");
		glfwTerminate();
		return -1;
	}
    int glVersion[2] = { -1, 1 };
    glGetIntegerv(GL_MAJOR_VERSION, &glVersion[0]);
    glGetIntegerv(GL_MINOR_VERSION, &glVersion[1]);
    gl_debug(__FILE__, __LINE__);
	printf("»спользование OpenGL: %d.%d\n", Version[0], Version[1]);
    printf("»спользование рендера: %s\n", glGetString(GL_RENDERER));
    printf("язык затенени€: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

    glClearColor(1.0, 0.0, 0.0, 1.0); // игровой цикл
    while (!glfwWindowShouldClose(window))
	{
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window); //вызов буффера
        glfwPollEvents(); // обработка событий
	}
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}