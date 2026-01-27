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
        , m_brightness(1.0f)
        , m_contrast(1.0f)
        , m_saturation(1.0f)
{
    // 设置窗口属性
    setAttribute(Qt::WA_TranslucentBackground, false);
    setAttribute(Qt::WA_AlwaysStackOnTop, false);
    setAutoFillBackground(false);
    
    // 设置样式
    setStyleSheet("VideoOpenGLWidget { background-color: #000000; border: 2px solid #333333; border-radius: 12px; box-shadow: 0 8px 32px rgba(0, 0, 0, 0.3); margin: 10px; } VideoOpenGLWidget:hover { border-color: #4A90E2; box-shadow: 0 12px 48px rgba(74, 144, 226, 0.4); }");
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

    // 编译着色器程序，添加亮度、对比度、饱和度调整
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
        uniform float brightness;
        uniform float contrast;
        uniform float saturation;

        void main()
        {
            // 获取原始纹理颜色
            vec4 color = texture(ourTexture, TexCoord);
            
            // 调整亮度和对比度
            vec3 adjustedColor = color.rgb * brightness;
            adjustedColor = (adjustedColor - 0.5) * contrast + 0.5;
            
            // 调整饱和度
            float gray = dot(adjustedColor, vec3(0.299, 0.587, 0.114));
            adjustedColor = mix(vec3(gray), adjustedColor, saturation);
            
            // 保持原始透明度
            FragColor = vec4(adjustedColor, color.a);
        }
    )";

    shaderProgram = new QOpenGLShaderProgram();
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
    shaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
    shaderProgram->link();

    // 设置顶点数据
    float vertices[] = {
            // positions          // texture coords
            1.0f,  1.0f, 0.0f,   0.0f, 0.0f,   // top right -> 纹理左下
            1.0f, -1.0f, 0.0f,   0.0f, 1.0f,   // bottom right -> 纹理左上
            -1.0f, -1.0f, 0.0f,   1.0f, 1.0f,   // bottom left -> 纹理右上
            -1.0f,  1.0f, 0.0f,   1.0f, 0.0f    // top left -> 纹理右下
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

    // 启用深度测试和混合
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // 设置背景色为深灰色，增强视觉效果
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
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
        
        // 设置着色器参数
        shaderProgram->setUniformValue("brightness", m_brightness);
        shaderProgram->setUniformValue("contrast", m_contrast);
        shaderProgram->setUniformValue("saturation", m_saturation);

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
    makeCurrent();

    if (frame.isNull()) {
        // 如果接收到空图像，清理纹理资源，显示黑色背景
        if (texture) {
            delete texture;
            texture = nullptr;
            textureInitialized = false;
        }
        // 重置视频尺寸
        videoSize = QSize();
    } else {
        // 转换图像格式为RGBA，这是OpenGL常用的格式
        QImage image = frame.convertToFormat(QImage::Format_RGBA8888);

        // 更新视频尺寸
        videoSize = image.size();

        // 创建或更新纹理
        if (!texture || texture->width() != image.width() || texture->height() != image.height()) {
            // 如果纹理存在但尺寸不匹配，删除旧纹理
            if (texture) {
                delete texture;
                texture = nullptr;
            }
            
            // 创建新纹理
            texture = new QOpenGLTexture(QOpenGLTexture::Target2D);
            if (!texture->create()) {
                qWarning() << "Failed to create texture";
                doneCurrent();
                return;
            }
            
            texture->setSize(image.width(), image.height());
            texture->setFormat(QOpenGLTexture::RGBA8_UNorm);
            texture->allocateStorage();
            texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
            texture->setMagnificationFilter(QOpenGLTexture::Linear);
            texture->setWrapMode(QOpenGLTexture::ClampToEdge);
            textureInitialized = true;
        }
        
        // 更新纹理数据
        texture->setData(QOpenGLTexture::RGBA, QOpenGLTexture::UInt8, image.constBits());
        texture->generateMipMaps();
    }

    // 请求重绘
    update();
    doneCurrent();
}

void VideoOpenGLWidget::setBrightness(float brightness)
{
    m_brightness = brightness;
    update();
}

void VideoOpenGLWidget::setContrast(float contrast)
{
    m_contrast = contrast;
    update();
}

void VideoOpenGLWidget::setSaturation(float saturation)
{
    m_saturation = saturation;
    update();
}

void VideoOpenGLWidget::resetVideoDisplay()
{
    makeCurrent();
    
    // 清理纹理资源
    if (texture) {
        delete texture;
        texture = nullptr;
        textureInitialized = false;
    }
    
    // 重置视频尺寸
    videoSize = QSize();
    
    // 请求重绘，显示黑色背景
    update();
    
    doneCurrent();
}
