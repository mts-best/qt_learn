#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <vtkSmartPointer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkConeSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 创建 VTK 渲染窗口和渲染器
    auto renderWindow = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    m_renderer = vtkSmartPointer<vtkRenderer>::New();
    renderWindow->AddRenderer(m_renderer);

    // 创建 Qt 侧的 VTK 显示控件
    m_vtkWidget = new QVTKOpenGLNativeWidget(this);
    m_vtkWidget->setRenderWindow(renderWindow);

    // 最小 VTK 模板：创建一个带颜色的圆锥体
    m_renderer->SetBackground(0.1, 0.15, 0.2);  // 深蓝灰色背景

    auto coneSource = vtkSmartPointer<vtkConeSource>::New();
    coneSource->SetResolution(32);              // 锥体侧面分辨率

    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(coneSource->GetOutputPort());

    auto actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1.0, 0.55, 0.0);  // 橙色

    m_renderer->AddActor(actor);
    m_renderer->ResetCamera();

    // 将 VTK 控件嵌入到 UI 容器中
    QVBoxLayout *layout = new QVBoxLayout(ui->vtkContainer);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_vtkWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}
