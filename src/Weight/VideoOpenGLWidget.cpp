//
// Created by 30746 on 2026/1/15.
//
#include "VideoOpenGLWidget.h"
#include <QtOpenGL/QOpenGLShaderProgram>
#include <QtOpenGL/QOpenGLBuffer>
#include <QtOpenGL/QOpenGLVertexArrayObject>
#include <QDebug>
#include <QtOpenGL/QOpenGLFunctions_4_5_Core>
VideoOpenGLWidget::VideoOpenGLWidget(QWidget *parent)
        : QOpenGLWidget(parent)
        , shaderProgram(nullptr)
        , texture(nullptr)
        , VAO(0)
        , VBO(0)
        , EBO(0)
        , textureInitialized(false)
{

}

VideoOpenGLWidget::~VideoOpenGLWidget()
{
    // 在 OpenGL 上下文有效时清理资源
    makeCurrent();
    if (texture) {
        delete texture;
    }
    if (shaderProgram) {
        delete shaderProgram;
    }
    // 清理 VAO/VBO/EBO
    if (VAO != 0) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }
    doneCurrent();
}

void VideoOpenGLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    // 编译着色器程序
    const char *vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec2 aTexCoord;

        out vec2 TexCoord;

        void main()
        {
            gl_Position = vec4(aPos, 1.0);
            TexCoord = aTexCoord;
        }
    )";

    const char *fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;

        in vec2 TexCoord;

        uniform sampler2D ourTexture;

        void main()
        {
            FragColor = texture(ourTexture, TexCoord);
        }
    )";

    shaderProgram = new QOpenGLShaderProgram();
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
    shaderProgram->link();

    // 设置顶点数据
    float vertices[] = {
            // positions          // texture coords
            1.0f,  1.0f, 0.0f,   1.0f, 0.0f,   // top right -> 纹理底部
            1.0f, -1.0f, 0.0f,   1.0f, 1.0f,   // bottom right -> 纹理顶部
            -1.0f, -1.0f, 0.0f,   0.0f, 1.0f,   // bottom left -> 纹理顶部
            -1.0f,  1.0f, 0.0f,   0.0f, 0.0f    // top left -> 纹理底部
    };
    unsigned int indices[] = {
            0, 1, 3,   // first triangle
            1, 2, 3    // second triangle
    };

    // 创建 VAO、VBO、EBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // 位置属性
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // 纹理坐标属性
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void VideoOpenGLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void VideoOpenGLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (shaderProgram && texture && textureInitialized) {
        shaderProgram->bind();
        glBindVertexArray(VAO);

        texture->bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        texture->release();

        glBindVertexArray(0);
        shaderProgram->release();
    } else {
        // 如果纹理未初始化，显示黑色背景
        glClear(GL_COLOR_BUFFER_BIT);
    }
}

void VideoOpenGLWidget::updateFrame(const QImage& frame)
{
    if (frame.isNull()) {
        return;
    }

    makeCurrent();

    // 转换图像格式为RGBA，这是OpenGL常用的格式
    QImage image = frame.convertToFormat(QImage::Format_RGBA8888);

    // 更新视频尺寸
    videoSize = image.size();

    // 创建或更新纹理
    if (!texture) {
        texture = new QOpenGLTexture(image);
        texture->setMinificationFilter(QOpenGLTexture::Linear);
        texture->setMagnificationFilter(QOpenGLTexture::Linear);
        texture->setWrapMode(QOpenGLTexture::ClampToEdge);
        textureInitialized = true;
    } else {
        texture->destroy(); // 销毁旧纹理
        texture->create();
        texture->setSize(image.width(), image.height());
        texture->setFormat(QOpenGLTexture::RGBA8_UNorm);
        texture->allocateStorage(QOpenGLTexture::RGBA, QOpenGLTexture::UInt8);
        texture->setData(QOpenGLTexture::RGBA, QOpenGLTexture::UInt8, image.constBits());
        texture->setMinificationFilter(QOpenGLTexture::Linear);
        texture->setMagnificationFilter(QOpenGLTexture::Linear);
        texture->setWrapMode(QOpenGLTexture::ClampToEdge);
    }

    // 请求重绘
    update();
    doneCurrent();
}