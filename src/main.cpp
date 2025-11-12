#include <print>
#include <fstream>
#include <sstream>
#include <string>

#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <learnopengl/library/library.hpp>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // resize the viewport
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
    if ( glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS )
    {
        glfwSetWindowShouldClose(window, true);
    }
}

int checkShader(unsigned int shader)
{
    int  success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if ( !success )
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::print("Error compiling shader: {}", infoLog);
    }

    return success;
}

int checkProgram(unsigned int program)
{
    int  success;
    char infoLog[512];
    glGetProgramiv(program, GL_COMPILE_STATUS, &success);

    if ( !success )
    {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::print("Error compiling program: {}", infoLog);
    }

    return success;
}

std::string readShaderSource(const char* path)
{
    std::ifstream fs(path);
    if ( fs.is_open() )
    {
        std::ostringstream buffer;
        std::string st;
        while ( std::getline(fs, st) ) 
        {   
            buffer << st << std::endl;
        }
        fs.close();
        return buffer.str();
    }
    else {
        throw std::runtime_error(std::format("Can't open source {}", path));
    }
}

int main(int argc, char** argv)
{
    // this is an example to a library call, you can remove this!
    Lib lib;
    lib.sayHello();

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    
    const int width = 1280;
    const int height = 720;

    GLFWwindow* window = glfwCreateWindow(width, height, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::print("Failed to initialize window");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::print("Failed to initialize GLAD");
        return -1;
    }    

    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f,
         0.5f,  0.5f, 0.0f
    };  

    unsigned int indices[] = {
        0, 1, 2,
        1, 2, 3
    };

    std::println("Compiling vertex shader");
    unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    std::string vertex_shader_src = readShaderSource("shaders/vertex.vert");
    const char* v_src_ptr = vertex_shader_src.c_str();
    glShaderSource(vertex_shader, 1, &v_src_ptr, NULL);
    glCompileShader(vertex_shader);
    int info_code_vertex = checkShader(vertex_shader);
    if ( !info_code_vertex ) {
        return info_code_vertex;
    }

    std::println("Compiling fragment shader");
    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    std::string fragment_shader_src = readShaderSource("shaders/fragment.frag");
    const char* f_src_ptr = fragment_shader_src.c_str();
    glShaderSource(fragment_shader, 1, &f_src_ptr, NULL);
    glCompileShader(fragment_shader);
    int info_code_frag = checkShader(fragment_shader);
    if ( !info_code_frag ) {
        return info_code_frag;
    }

    // shader program links both vertex and frag
    std::println("Linking program");
    unsigned int shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    int info_code_prog = checkProgram(shader_program);
    if ( !info_code_prog )
    {
        return info_code_prog;
    }
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // create vertex array
    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // create buffer for vertices
    unsigned int vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // create element buffer
    unsigned int ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // set up attribute pointer
    // location = 0, size = 3 values per vertex, floating point type
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); 

    // render loop
    while ( !glfwWindowShouldClose(window) )
    {
        // process events
        processInput(window);

        // render something
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program);
        glBindVertexArray(vao);
        glBindBuffer(ebo, GL_ELEMENT_ARRAY_BUFFER);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // clean up
    glDeleteProgram(shader_program);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glfwTerminate();

    return 0;
}