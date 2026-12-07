#include "mainwindow.h"
#include "ui_mainwindow.h"

// かまぼこ型をポリゴンに変換する
QPolygonF archPoly(
  QList<QPointF> &cp,   // IN  3次ベジェ曲線 制御点 (4点)
  int div)              // IN  分割数
{
	QPolygonF poly;
    for(int i=0;i<=div;i++){
		double t=1.0/div*i;
        QPointF p= (-cp[0]+3*cp[1]-3*cp[2]+cp[3])*t*t*t
                  +(3*cp[0]-6*cp[1]+3*cp[2])*t*t
                  +(-3*cp[0]+3*cp[1])*t
                  +cp[0];
        poly<<p;
	}
	return poly;
}

// ポリゴンの面積を求める
double polyArea(
  QPolygonF &poly)      // IN  ポリゴン
{
	int n=poly.size();
    double area=0;
    for(int i=0;i<n;i++){
        area+=(poly[i].x()*poly[(i+1)%n].y()-poly[(i+1)%n].x()*poly[i].y())/2;
    }
    return area;
}

// かまぼこ型の面積を求める
double archArea(
  QList<QPointF> &cp)   // IN  3次ベジェ曲線 制御点 (4点)
{
	return
        ((-6*cp[1].x()-3*cp[2].x()+9*cp[3].x())*cp[0].y()
        +(6*cp[0].x()-3*cp[2].x()-3*cp[3].x())*cp[1].y()
		+(3*cp[0].x()+3*cp[1].x()-6*cp[3].x())*cp[2].y()
        +(-9*cp[0].x()+3*cp[1].x()+6*cp[2].x())*cp[3].y())/20;
}

MainWindow::MainWindow(QWidget *parent)
: QMainWindow(parent)
, ui(new Ui::MainWindow)
{
	ui->setupUi(this);
    scene.setSceneRect(0,0,ui->graphicsView->width()-2,ui->graphicsView->height()-2);
    ui->graphicsView->setScene(&scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    cp<<QPointF(180,170);
    cp<<QPointF(220,70);
    cp<<QPointF(20,70);
    cp<<QPointF(60,170);
    scp=-1;
    curveDisp(true);
    calcDisp();

    connect(&scene,SIGNAL(mouseMove(QGraphicsSceneMouseEvent*)),this,SLOT(mouseMove(QGraphicsSceneMouseEvent*)));
    connect(&scene,SIGNAL(mousePress(QGraphicsSceneMouseEvent*)),this,SLOT(mousePress(QGraphicsSceneMouseEvent*)));
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::mouseMove(QGraphicsSceneMouseEvent *mouseEvent)
{
    if((mouseEvent->buttons()&Qt::LeftButton)&&scp>=0){
        QPointF pos=mouseEvent->scenePos();
        cp[scp]=pos;
        curveDisp(false);
        calcDisp();
    }
}

void MainWindow::mousePress(QGraphicsSceneMouseEvent *mouseEvent)
{
	if(mouseEvent->buttons() & Qt::LeftButton){
        QPointF pos=mouseEvent->scenePos();
        scp=-1;
        for(int i=0;i<4;i++){
            if(QLineF(pos,cp[i]).length()<=5){
                scp=i;
            }
        }
    }
}

void MainWindow::on_spinBox_valueChanged(int arg1)
{
    calcDisp();
}

void MainWindow::curveDisp(bool bInit)
{
    QPainterPath curve(cp[0]);
    curve.cubicTo(cp[1],cp[2],cp[3]);
    curve.lineTo(cp[0]);
    for(int i=0;i<4;i++){
        curve.addEllipse(cp[i].x()-2.5,cp[i].y()-2.5,5,5);
        curve.addText(cp[i]+QPointF(-7,15),QFont(),QString("P%1").arg(i));
    }
    if(bInit)
        ci=scene.addPath(curve);
    else
        ci->setPath(curve);
}

void MainWindow::calcDisp()
{
    int div=ui->spinBox->value();
    QPolygonF poly=archPoly(cp,div);
    double areaP=-polyArea(poly);   // 描画座標は上下逆なので符号反転する
    double areaG=-archArea(cp);     // 描画座標は上下逆なので符号反転する
    ui->lineEdit_P->setText(QString("%1").arg(areaP,0,'f',3));
    ui->lineEdit_G->setText(QString("%1").arg(areaG,0,'f',3));
}
