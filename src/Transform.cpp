#include "../Transform.h"

/// <summary>
/// Set the transformation matrix to a matrix unit
/// (No scaling, rotation or shifting).
/// </summary>
void CTransform::Initialize() 
{
    trans = glm::mat4(1.0f);
}

/// <summary>
/// This method is called upon every frame, it calculates 
/// the model-, view- and projection matrix for the shader.
/// </summary>
/// <param name="shader">The shader of the game object</param>
/// <param name="camera">The camera that is controlled by the user</param>
void CTransform::Run(const CShader& shader, const CCamera& camera)
{
    //Start with unit matrix
    glm::mat4 model = glm::mat4(1.0f);
    //Rotate the object over time around its own axis
    model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    //Get the camera perspective to change view matrix dynamically
    glm::mat4 view = camera.GetViewMatrix();

    //Get the window pointer from camera to catch window size
    GLFWwindow* win = camera.GetWindow();
    //Back up stats, for case of no avialable window
    int width = 800, height = 600;
    //If windwo is availaible, get frame buffer stats
    if (win) glfwGetFramebufferSize(win, &width, &height);

    //Height cant be 0
    if (height == 0) height = 1; 
    //Calculate aspect ratios so object wont appear distorted
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    //Create 3D effect with depth 
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

    //Combines all of the matrixes
    glm::mat4 mvp = projection * view * model;

    //Make the shader get the combined matrixes and apply
    unsigned int mvpLoc = glGetUniformLocation(shader.GetProgramID(), "transform");
    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvp));

}

void CTransform::Finalize()
{

}