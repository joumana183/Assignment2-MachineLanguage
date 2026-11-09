#pragma once
#include <QLabel>
#include <QWidget>
#include <vector>

#include "CPU.h"
#include "Memory.h"

class QFrame;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QScrollArea;
class QTimer;

// One cell of the 16 x 16 memory grid. Double-click to edit.
class MemCell : public QLabel {
    Q_OBJECT
public:
    MemCell(int addr, QWidget* parent = nullptr);
    void setView(int value, int state);   // state: 0 plain, 1 program, 2 IR, 3 PC
signals:
    void edited(int addr);
protected:
    void mouseDoubleClickEvent(QMouseEvent*) override { emit edited(addr_); }
private:
    int addr_, key_ = -1, value_ = -1;
};

class MainWindow : public QWidget {
    Q_OBJECT
public:
    MainWindow();
    static void setScale(double k);

    bool openFile(const QString& path);
    bool loadWords(const std::vector<unsigned short>& words, int start, const QString& name);
    void stepPhase();     // fetch -> decode -> execute, one phase per call
    void runAll();
    void resetAll();

private:
    // ---- the machine (your engine) ----
    Memory mem_;
    CPU cpu_;
    unsigned char snap_[256] = {0};

    // ---- program that is loaded ----
    std::vector<unsigned short> words_;
    int start_ = 0;
    int n_ = 0;
    std::vector<char> executed_;

    // ---- what the display shows ----
    int phase_ = 0;            // 0 idle, 1 fetched, 2 decoded, 3 executed
    int irAddr_ = -1;
    unsigned irWord_ = 0;
    int dispPc_ = 0;
    unsigned regRead_ = 0, regWrite_ = 0;
    QString cuText_, aluTop_, aluBot_;
    int steps_ = 0;
    bool running_ = false;

    // ---- widgets ----
    MemCell* cell_[256];
    QLabel *pcVal_, *irVal_, *cuVal_, *aluTopL_, *aluBotL_, *aluFlags_, *fileLabel_, *status_;
    QLabel* pill_[3];
    QLabel* regVal_[16];
    QFrame* regFrame_[16];
    QPlainTextEdit* screen_;
    QLineEdit* loadAt_;
    QPushButton *runBtn_, *stepBtn_, *resetBtn_, *openBtn_;
    QScrollArea* cardScroll_;
    QWidget* cardHolder_ = nullptr;
    std::vector<QLabel*> cards_;
    std::vector<QString> cardText_;
    std::vector<int> cardState_;
    QTimer* timer_;

    void buildUi();
    void rebuildCards();
    void setStatus(const QString& text, const QString& color = "#4ade80");
    void restoreSnapshot();
    void doFetch();
    void doDecode();
    void doExecute();
    void finishCheck();
    void onTick();
    void onCellEdited(int addr);
    void onLoadAtChanged();
    void refresh();
};
