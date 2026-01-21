//
// Created by 30746 on 2026/1/15.
//

#ifndef FFMPLAYER_VIDEOOPENGLWIDGET_H
#define FFMPLAYER_VIDEOOPENGLWIDGET_H
#include <QtOpenGLWidgets/QOpenGLWidget>
#include <QtOpenGL/QOpenGLShaderProgram>
#include <QtOpenGL/QOpenGLBuffer>
#include <QtOpenGL/QOpenGLVertexArrayObject>
#include<QtOpenGL/QOpenGLTexture>
#include <QtOpenGL/QOpenGLFunctions_4_5_Core>
class VideoOpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions_4_5_Core
{
Q_OBJECT

public:
    explicit VideoOpenGLWidget(QWidget *parent = nullptr);
    ~VideoOpenGLWidget();

public slots:
    void updateFrame(const QImage& frame);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    QOpenGLShaderProgram *shaderProgram;
    QOpenGLTexture *texture;
    GLuint VAO, VBO, EBO;
    bool textureInitialized;
    QSize videoSize;

};


#endif //FFMPLAYER_VIDEOOPENGLWIDGET_H
