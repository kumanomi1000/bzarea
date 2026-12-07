#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsSceneMouseEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Scene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr){ Q_UNUSED(parent) }

signals:
    void mouseMove(QGraphicsSceneMouseEvent *mouseEvent);
    void mousePress(QGraphicsSceneMouseEvent *mouseEvent);

protected:
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent) override
    { emit mouseMove(mouseEvent); }
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent) override
    { emit mousePress(mouseEvent); }
};

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow(QWidget *parent = nullptr);
	~MainWindow();

private slots:
	void mouseMove(QGraphicsSceneMouseEvent *mouseEvent);
	void mousePress(QGraphicsSceneMouseEvent *mouseEvent);
    void on_spinBox_valueChanged(int arg1);
    void on_checkBox_toggled(bool checked);

private:
	Scene scene;
    QGraphicsPathItem *picp;    // 制御点のパス図形アイテム
    QGraphicsPathItem *pibz;    // ベジェ曲線のパス図形アイテム
    QGraphicsPathItem *piab;    // 近似折線のパス図形アイテム
    QList<QPointF> cp;          // 制御点
    QPolygonF aprxbz;           // 近似折線
    int scp;                    // 選択中の制御点 (-1だと選択なし)
    void curveDisp(bool bInit); // ベジェ曲線を表示する
    void polyDisp(bool bInit);  // 近似折線を表示する
    void calcDisp();            // 面積を計算して表示する

private:
	Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
