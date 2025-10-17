#ifndef SOLARSYSTEMGLWIDGET_H
#define SOLARSYSTEMGLWIDGET_H

#include "celestialbody.h"
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QTimer>
#include <QPoint>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainter>

class SolarSystemGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT 
private:
    QTimer *animationTimer;
    QList<PlanetData*> allPlanetData;
    QList<CelestialBody*> bodies;
    
    float zoomLevel = 1.0f;
    QPoint lastMousePos;
    float rotationX = 0.0f;
    float rotationY = 0.0f;

private slots:
    void updateAnimation();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawSphere(float radius, int slices, const QColor& color, bool isSun);
    void drawStars(int count, float maxDistance);
    void drawTextOverlay(QPainter *painter, const QPoint& screenPos, const QString& text);
    bool projectToScreen(float x, float y, float z, QPoint *screenPos);

public:
    explicit SolarSystemGLWidget(QWidget *parent = nullptr);
    ~SolarSystemGLWidget() override;
};

#endif // SOLARSYSTEMGLWIDGET_H
