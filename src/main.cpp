#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stb_image.h>

//for now, states vertecies. please find a way to make these seperate file shit for reading
float vertices[] = {
	//positions            //texture coords
     0.5f,  0.5f, 0.0f,    1.0f, 1.0f, // top right
     0.5f, -0.5f, 0.0f,    1.0f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f,    0.0f, 0.0f, // bottom left
    -0.5f,  0.5f, 0.0f,    0.0f, 1.0f  // top left
};
unsigned int indices[] = {  // note that we start from 0!
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};

//makes spots in memory for shaders to go when we read and compile them later
const char *vertexShaderSource;
const char *fragmentShaderSource;

//defining VBO's, VAO's, and EBO's
unsigned int VBO;
unsigned int VAO;
unsigned int EBO;

//helper function. defines readFile()
std::string readFile(const std::string& filePath) {
    std::ifstream fileStream(filePath);
    if (!fileStream.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    return buffer.str();
}


void GLAPIENTRY MessageCallback(GLenum source, GLenum type, GLuint id,
                                GLenum severity, GLsizei length,
                                const GLchar* message, const void* userParam) {
    if (type == GL_DEBUG_TYPE_ERROR) {
        fprintf(stderr, "GL ERROR: %s\n", message);
    }
}


int main() {

//telling the computer where to find shaders and stuffing that info into an array for later
std::vector<std::string> file_paths = {"assets/shaders/vertex.vert", "assets/shaders/fragment.frag"};

//make window
glfwInit();
GLFWwindow* window = glfwCreateWindow(800, 600, "Rectangle", NULL, NULL);
if (!window){
	std::cout << "you banged the window, idiot" << std::endl;
	glfwTerminate();
	return -1;
}
glfwMakeContextCurrent(window);

 if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        std::cout << "Failed to initialize OpenGL context" << std::endl;
        return -1;
    }

// Enable debug output
glEnable(GL_DEBUG_OUTPUT);
glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // Ensures callback fires immediately on the offending line
glDebugMessageCallback(MessageCallback, 0);


//RENDER SETUP SECTION
glViewport(0,0,800,600);

// generate box texture
GLuint texture;
glGenTextures(1, &texture);
glBindTexture(GL_TEXTURE_2D, texture);
std::cout << texture << std::endl;
//set parameters
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//load image, create texture, generate mipmap
int width, height, nrChannels;
unsigned char *data = stbi_load("assets/textures/container.jpg", &width, &height, &nrChannels, 0);
if (data) {
glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
glGenerateMipmap(GL_TEXTURE_2D);
std::cout << "texture loaded successfully" << std::endl;
std::cout << width << "," << height << "," << "stored at:" << &data << " nrChannels:" << nrChannels << std::endl;
}
else
{
std::cout << "no texture worko" << std::endl;
};
stbi_image_free(data);

//define VBO bullshit
glGenBuffers(1, &VBO);
glBindBuffer(GL_ARRAY_BUFFER, VBO);
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

//define EBO bullshit
glGenBuffers(1, &EBO);
glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

//define vertex shader bullshit
std::string vertexSource = readFile(file_paths[0]);
vertexShaderSource = vertexSource.c_str();
unsigned int vertexShader;
vertexShader = glCreateShader(GL_VERTEX_SHADER);
glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
glCompileShader(vertexShader);

//define fragment shader bullshit
std::string fragmentSource = readFile(file_paths[1]);
fragmentShaderSource = fragmentSource.c_str();
unsigned int fragmentShader;
fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
glCompileShader(fragmentShader);

//make shader program for our lovely overlords
unsigned int shaderProgram;
shaderProgram = glCreateProgram();
glAttachShader(shaderProgram, vertexShader);
glAttachShader(shaderProgram, fragmentShader);
glLinkProgram(shaderProgram);

// use our lovely CUSTOM shader program and destroy all our hard work
glUseProgram(shaderProgram);
glDeleteShader(vertexShader);
glDeleteShader(fragmentShader);

// tell the computer the obvious
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);
glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(1);

// generating VAO, and linking it with the VBO
glGenVertexArrays(1, &VAO);
glBindVertexArray(VAO);

glBindBuffer(GL_ARRAY_BUFFER, VBO);
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);
glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
glEnableVertexAttribArray(1);

//use shader
glUseProgram(shaderProgram);
glUniform1i(glGetUniformLocation(shaderProgram, "boxTexture"), 0);
//LOOP
while(!glfwWindowShouldClose(window))
{
// clears the screen
glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
glClear(GL_COLOR_BUFFER_BIT);

glBindTextureUnit(0, texture);

//pick up the pencil
glUseProgram(shaderProgram);

//RENDER SHIT HERE
//std::cout << width << "," << height << "," << "stored at:" << &data << nrChannels << std::endl;
glBindVertexArray(VAO);
glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
//glBindVertexArray(0);

//STOP WITH THE RENDER COMMANDS
	glfwSwapBuffers(window);
	glfwPollEvents();
}

//oki  we done :3
glfwTerminate();
return 0;
}
