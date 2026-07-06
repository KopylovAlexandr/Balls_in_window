#include "mainwindow.h"

#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QTimer>
#include <vector>

class Ball{
public:
    //Конструктор класса с заданием начальной позиции шарика
    Ball(int startX, int startY, int startVx = 1, int startVy = 1, int startRad = 15){
        x = startX;
        y = startY;
        vx = startVx;
        vy = startVy;
        radius = startRad;
    }

    //Функция перемещения шарика по полю
    void move(const int fw, const int fh){
        x += vx;
        y += vy;
        check_collision(fw, fh);
    }

    //Геттеры для получчения координат и радиуса шарика
    int getX() const {return x;}
    int getY() const {return y;}
    int getRadius() const {return radius;}

private:
    int x,y;
    int vx,vy;
    int radius;

    //Функция проверки удара шарика о стенку поля и изменение направления скорости
    void check_collision(int fieldwidth, int fieldheight){
        if (x - radius <= 0 || x + radius >= fieldwidth){
            vx = -vx;
        }

        if (y - radius <= 0 || y + radius >= fieldheight){
            vy = -vy;
        }
    }
};

class FieldWidget : public QWidget{
    Q_OBJECT
public:
    FieldWidget(QWidget *parent = nullptr) : QWidget(parent) {
        // Настраиваем размер окна
        resize(800, 600);
        setWindowTitle("Balls");

        // Создаем и настраиваем таймер
        timer = new QTimer(this);
        // Подключаем сигнал таймера (каждые ~16мс) к нашему слоту updateFrame
        connect(timer, &QTimer::timeout, this, &FieldWidget::updateFrame);
        timer->start(16); // 16 мс ≈ 60 кадров в секунду

        // Добавляем начальные шарики для теста
        balls.emplace_back(100, 100, 3, 2, 15);
        balls.emplace_back(400, 300, -2, 3, 20);
        balls.emplace_back(200, 500, -2, 8, 10);
        balls.emplace_back(400, 100, -2, 5, 40);
        balls.emplace_back(500, 50, 2, 5, 30);
    }

    void updateFrame() {
        // Обновляем логику всех шариков
        for (auto &ball : balls) {
            ball.move(width(), height()); // Передаем текущие размеры поля
        }

        // Запрашиваем перерисовку виджета
        update();
    }
private:
    QTimer *timer;
    std::vector<Ball> balls;

protected:
    // Этот метод вызывает сам Qt, когда нужно нарисовать виджет
    void paintEvent(QPaintEvent *event) override {
        // Создаем художника (QPainter), который будет рисовать на этом виджете
        QPainter painter(this);



        // Включаем сглаживание (чтобы шарики были круглыми, а не квадратными)
        painter.setRenderHint(QPainter::Antialiasing);

        // Очищаем фон (закрашиваем всё белым)
        painter.fillRect(rect(), Qt::black);

        // Рисуем каждый шарик
        for (const auto &ball : balls) {
            int r = ball.getRadius();
            // Настраиваем кисть (цвет заполнения)
            painter.setBrush(Qt::red);
            // Настраиваем перо (цвет обводки, nullptr - без обводки)
            painter.setPen(Qt::black);

            // Рисуем эллипс
            painter.drawEllipse(ball.getX() - r, ball.getY() - r, 2*r, 2*r);
        }
    }
};



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    FieldWidget w;
    w.show();
    return a.exec();
}


#include "main.moc"
