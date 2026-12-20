
#include <QApplication>
#include "TrendingHashtags.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    TrendingHashtags window;

    window.show();

    return app.exec();
}
