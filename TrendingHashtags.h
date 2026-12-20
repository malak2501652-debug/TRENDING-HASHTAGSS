
#ifndef TRENDINGHASHTAGS_H
#define TRENDINGHASHTAGS_H

#include <QWidget>

class QTextEdit;
class QSpinBox;        // el hagat ely btzhr lluser
class QPushButton;
class QTableWidget;

class TrendingHashtags : public QWidget //inherts from qwidget 
{
    Q_OBJECT //allows the class to use qt objects

public:
    //prevents automatic conversions
   explicit TrendingHashtags(QWidget* parent = nullptr);
    ~TrendingHashtags();

private:
    QTextEdit* postInput;
    QSpinBox* kInput;
    QPushButton* analyzeButton;    //We use a pointer to keep track of the widget we created, so we can access it later.
    QTableWidget* hashtagTable;
    QTableWidget* wordTable;

    void analyzePosts();
};

#endif
