#include <GLFW/glfw3.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <cmath>
#include <iostream>

void setup2d(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-10,10,-10,10,-5,5);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

class Qua{
    public:
      float x,y;
      float w,h;
      Qua(float x1, float y1, float w1, float h1){
        x = x1; y = y1; w = w1; h = h1;
      };
      void draw(){
        glBegin(GL_QUADS);
        glVertex2f(x - w, y + h);
        glVertex2f(x + w, y + h);
        glVertex2f(x + w, y - h);
        glVertex2f(x - w, y - h);
        glEnd();
      }
};

void mac(float x, float y){
    glBegin(GL_QUADS);
    glVertex2f(x - 0.2, y + 0.2);
    glVertex2f(x + 0.2, y + 0.2);
    glVertex2f(x + 0.2, y - 0.2);
    glVertex2f(x - 0.2, y - 0.2);
    glEnd();
}

int main(){
    bool pode = true;
    srand(time(0));
    float xm = - 10 + (float(rand()) / RAND_MAX) * 20;
    float ym = - 10 + (float(rand()) / RAND_MAX) * 20;
    std::vector<Qua> corp;
    std::deque<std::deque<float>> positions;
    int n = 1;

    Qua qua(0.0f,0.0f,0.3f,0.3f);
    corp.push_back(qua);

    if (!glfwInit()){
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(650,650,"Universe",NULL, NULL);

    glfwMakeContextCurrent(window);

    setup2d();

    float xd = corp[0].x;
    float yd = corp[0].y;
    float x=0,y=0;
    bool frente,tras,esquerda,direita = false;
    while (!glfwWindowShouldClose(window)){
        glLoadIdentity();
        glClear(GL_COLOR_BUFFER_BIT);
        if (glfwGetKey(window,GLFW_KEY_W) == GLFW_PRESS){
            x = 0;
            y = 0.3;
            frente=true;tras=false;esquerda=false;direita = false;
        }
        if (glfwGetKey(window,GLFW_KEY_S) == GLFW_PRESS){
            x = 0;
            y = -0.3;
            frente=false;tras=true;esquerda=false;direita = false;
        }
        if (glfwGetKey(window,GLFW_KEY_A) == GLFW_PRESS){
            x = -0.3;
            y = 0;
            frente=false;tras=false;esquerda=true;direita = false;
        }
        if (glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS){
            x = 0.3;
            y = 0;
            frente=false;tras=false;esquerda=false;direita = true;
        }
        

        if (
            corp[0].x - 0.3 < xm + 0.2 &&
            corp[0].x + 0.3 > xm - 0.2 &&
            corp[0].y - 0.3 < ym + 0.2 &&
            corp[0].y + 0.3 > ym - 0.2
        ){
            pode = false;
            n++;
            xm = - 10 + (float(rand()) / RAND_MAX) * 20;
            ym = - 10 + (float(rand()) / RAND_MAX) * 20;
            Qua novo(xd,yd,0.3,0.3);
            corp.push_back(novo);
            positions.push_back({novo.x, novo.y});
        }

        mac(xm,ym);
        
        corp[0].x += x;
        corp[0].y += y;
        float dx = corp[0].x - xd;
        float dy = corp[0].y - yd;
        if (n > 1){
            for (int i = 1; i < corp.size(); i++){
                corp[i].x = positions[i][0];
                corp[i].y = positions[i][1];
            }
        }

        for (int i = 0; i < corp.size(); i++){
            corp[i].draw();
        }
        if (sqrt(dx*dx + dy*dy) >= 0.5){
            xd = corp[0].x;
            yd = corp[0].y;
            positions.push_back({xd,yd});
        } 
        if (positions.size() > n) positions.pop_front();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}