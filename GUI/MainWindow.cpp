#include "MainWindow.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpressionValidator>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>
#include <QVBoxLayout>

#include "program.h"

// ============================================================================
//  Small helpers
// ============================================================================
namespace {

double K = 1.0;                                   // global size scale
int S(double v) { return qMax(1, qRound(v * K)); }

const char* MONO = "Consolas,'Courier New',monospace";
const char* SANS = "'Segoe UI',Arial,sans-serif";

// colours
const char* BG = "#0c1022";
const char* PANEL = "#131a35";
const char* LINE = "#2a3158";
const char* TEAL = "#2dd4bf";
const char* PURPLE = "#a78bfa";
const char* GREEN = "#4ade80";
const char* YELLOW = "#fbbf24";
const char* PINK = "#f472b6";
const char* ORANGE = "#fb923c";
const char* BLUE = "#60a5fa";
const char* CYAN = "#22d3ee";
const char* TEXT = "#e5e7ff";
const char* DIM = "#8a93c9";

QString hx(unsigned v, int w = 2) { return QString("%1").arg(v, w, 16, QChar('0')).toUpper(); }

QString panelStyle(const QString& id, const QString& color) {
    return QString("QFrame#%1{background:%2;border:%3px solid %4;border-radius:%5px;}")
        .arg(id, PANEL).arg(S(2)).arg(color).arg(S(14));
}

QLabel* chip(const QString& text, const QString& bg, const QString& fg = "#0c1022") {
    auto* l = new QLabel(text);
    l->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    l->setStyleSheet(QString("background:%1;color:%2;border-radius:%3px;padding:%4px %5px;"
                             "font-family:%6;font-weight:bold;font-size:%7px;")
                         .arg(bg, fg).arg(S(7)).arg(S(4)).arg(S(10)).arg(MONO).arg(S(11)));
    return l;
}

QLabel* label(const QString& text, double size, const QString& color, bool bold = false, bool mono = false) {
    auto* l = new QLabel(text);
    l->setStyleSheet(QString("color:%1;font-family:%2;font-size:%3px;font-weight:%4;background:transparent;")
                         .arg(color, mono ? MONO : SANS).arg(S(size)).arg(bold ? "bold" : "normal"));
    return l;
}

QString btnStyle(const QString& bg, const QString& fg, const QString& border) {
    return QString("QPushButton{background:%1;color:%2;border:%3px solid %4;border-radius:%5px;"
                   "font-family:%6;font-weight:bold;font-size:%7px;padding:%8px %9px;}"
                   "QPushButton:hover{border-color:#ffffff;}QPushButton:pressed{padding-top:%10px;}"
                   "QPushButton:disabled{color:#667;}")
        .arg(bg, fg).arg(S(2)).arg(border).arg(S(9)).arg(SANS).arg(S(14)).arg(S(9)).arg(S(18)).arg(S(11));
}

// ---- decoding (mirrors Instruction::decode in your engine) -----------------
struct Dec {
    bool ok = false;
    int op = 0, r = 0, s = 0, t = 0, xy = 0;
    bool isOut = false;
};

Dec decode(unsigned w) {
    Dec d;
    d.op = (w >> 12) & 0xF;
    d.r = (w >> 8) & 0xF;
    d.s = (w >> 4) & 0xF;
    d.t = w & 0xF;
    d.xy = w & 0xFF;
    switch (d.op) {
    case 1: case 2: case 5: case 6: case 7: case 8: case 9: case 0xB: d.ok = true; break;
    case 3: d.ok = true; d.isOut = (d.xy == 0xFF); break;
    case 4: d.ok = (d.r == 0); break;
    case 0xA: d.ok = (d.s == 0); break;
    case 0xC: d.ok = (w == 0xC000); break;
    default: d.ok = false;
    }
    return d;
}

QString opName(const Dec& d) {
    static const char* n[] = {"", "LOAD (from memory)", "LOAD (value)", "STORE", "MOVE", "ADD", "ADDF",
                              "OR", "AND", "XOR", "ROT", "JMP", "HALT"};
    return d.op >= 1 && d.op <= 0xC ? n[d.op] : "?";
}

QString decodeText(unsigned w) {
    Dec d = decode(w);
    if (!d.ok) return "opcode " + QString::number(d.op, 16).toUpper() + " = invalid instruction";
    QString f;
    switch (d.op) {
    case 1: case 2: case 0xB: f = QString("R=%1 · XY=%2").arg(d.r, 0, 16).arg(hx(d.xy)); break;
    case 3: f = d.isOut ? QString("R=%1 · XY=FF (screen)").arg(d.r, 0, 16)
                        : QString("R=%1 · XY=%2").arg(d.r, 0, 16).arg(hx(d.xy)); break;
    case 4: f = QString("R=%1 · S=%2").arg(d.s, 0, 16).arg(d.t, 0, 16); break;
    case 0xA: f = QString("R=%1 · X=%2").arg(d.r, 0, 16).arg(d.t, 0, 16); break;
    case 0xC: f = ""; break;
    default: f = QString("R=%1 · S=%2 · T=%3").arg(d.r, 0, 16).arg(d.s, 0, 16).arg(d.t, 0, 16);
    }
    QString head = QString("opcode %1 = %2").arg(d.op, 0, 16).arg(opName(d));
    return f.isEmpty() ? head : head + " · " + f;
}

QString describe(unsigned w) {
    Dec d = decode(w);
    auto R = [](int i) { return QString("R") + QString::number(i, 16).toUpper(); };
    if (!d.ok) return "invalid instruction";
    switch (d.op) {
    case 1: return QString("LOAD %1 ← [%2]").arg(R(d.r), hx(d.xy));
    case 2: return QString("LOAD %1 ← %2").arg(R(d.r), hx(d.xy));
    case 3: return d.isOut ? QString("STORE %1 → screen").arg(R(d.r))
                           : QString("STORE %1 → [%2]").arg(R(d.r), hx(d.xy));
    case 4: return QString("MOVE %1 → %2").arg(R(d.s), R(d.t));
    case 5: return QString("ADD %1 = %2 + %3").arg(R(d.r), R(d.s), R(d.t));
    case 6: return QString("ADDF %1 = %2 + %3 (float)").arg(R(d.r), R(d.s), R(d.t));
    case 7: return QString("OR %1 = %2 | %3").arg(R(d.r), R(d.s), R(d.t));
    case 8: return QString("AND %1 = %2 & %3").arg(R(d.r), R(d.s), R(d.t));
    case 9: return QString("XOR %1 = %2 ^ %3").arg(R(d.r), R(d.s), R(d.t));
    case 0xA: return QString("ROT %1 right by %2").arg(R(d.r)).arg(d.t);
    case 0xB: return QString("JMP to %1 if %2 = R0").arg(hx(d.xy), R(d.r));
    default: return "HALT";
    }
}

const std::vector<unsigned short> kDemo = {0x2002, 0x2103, 0x2204, 0x5301, 0x5432, 0x34FF, 0xC000};

} // namespace

// ============================================================================
//  MemCell
// ============================================================================
MemCell::MemCell(int addr, QWidget* parent) : QLabel(parent), addr_(addr) {
    setAlignment(Qt::AlignCenter);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setToolTip(QString("Address %1 (double-click to edit)").arg(hx(addr)));
}

void MemCell::setView(int value, int state) {
    if (value != value_) {
        value_ = value;
        setText(hx(value));
    }
    int key = state * 2 + (value != 0);
    if (key == key_) return;
    key_ = key;
    QString bg, fg;
    switch (state) {
    case 1: bg = TEAL; fg = "#06302b"; break;
    case 2: bg = PINK; fg = "#2b0a1c"; break;
    case 3: bg = YELLOW; fg = "#2e2200"; break;
    default: bg = "#10162d"; fg = value ? "#c7d2fe" : "#4b5380"; break;
    }
    setStyleSheet(QString("background:%1;color:%2;border-radius:%3px;font-family:%4;font-weight:bold;font-size:%5px;")
                      .arg(bg, fg).arg(S(5)).arg(MONO).arg(S(11)));
}

// ============================================================================
//  MainWindow: construction
// ============================================================================
void MainWindow::setScale(double k) { K = k; }

MainWindow::MainWindow() : cpu_(mem_) {
    setWindowTitle("Vole Machine: inside the hardware");
    setStyleSheet(QString("MainWindow{background:%1;}").arg(BG));
    setAutoFillBackground(true);
    QPalette p = palette();
    p.setColor(QPalette::Window, QColor(BG));
    setPalette(p);

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, [this] { onTick(); });

    buildUi();
    loadWords(kDemo, 0, "demo: add 3 numbers");
}

void MainWindow::buildUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(S(22), S(18), S(22), S(18));
    root->setSpacing(S(12));

    // ---------------- header ----------------
    auto* head = new QHBoxLayout;
    head->setSpacing(S(16));

    auto* titles = new QVBoxLayout;
    titles->setSpacing(S(2));
    titles->addWidget(label("Vole Machine: inside the hardware", 26, "#ffffff", true));
    head->addLayout(titles);
    head->addStretch();

    const char* pillText[] = {"1 FETCH", "2 DECODE", "3 EXECUTE"};
    for (int i = 0; i < 3; ++i) {
        pill_[i] = new QLabel(pillText[i]);
        pill_[i]->setAlignment(Qt::AlignCenter);
        head->addWidget(pill_[i]);
    }
    root->addLayout(head);

    // ---------------- toolbar ----------------
    auto* bar = new QFrame;
    bar->setObjectName("bar");
    bar->setStyleSheet(QString("QFrame#bar{background:#101630;border:%1px solid %2;border-radius:%3px;}")
                           .arg(S(2)).arg(LINE).arg(S(14)));
    auto* bl = new QHBoxLayout(bar);
    bl->setContentsMargins(S(16), S(12), S(16), S(12));
    bl->setSpacing(S(14));

    openBtn_ = new QPushButton("Open program...");
    openBtn_->setStyleSheet(btnStyle("#131a35", "#ffffff", "#8b93c4"));
    fileLabel_ = label("", 13, DIM, false, true);
    loadAt_ = new QLineEdit("00");
    loadAt_->setMaxLength(2);
    loadAt_->setAlignment(Qt::AlignCenter);
    loadAt_->setFixedSize(S(64), S(44));
    loadAt_->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9A-Fa-f]{0,2}"), loadAt_));
    loadAt_->setToolTip("Address in memory where the program is loaded (hex, even number)");
    loadAt_->setStyleSheet(QString("background:#0c1022;color:#ffffff;border:%1px solid #8b93c4;border-radius:%2px;"
                                   "font-family:%3;font-weight:bold;font-size:%4px;")
                               .arg(S(2)).arg(S(9)).arg(MONO).arg(S(17)));
    status_ = label("", 13, GREEN, true, true);
    runBtn_ = new QPushButton("Run all");
    runBtn_->setStyleSheet(btnStyle(GREEN, "#06240f", GREEN));
    stepBtn_ = new QPushButton("Step");
    stepBtn_->setStyleSheet(btnStyle(YELLOW, "#2e2200", YELLOW));
    resetBtn_ = new QPushButton("Reset");
    resetBtn_->setStyleSheet(btnStyle("#131a35", "#ffffff", "#8b93c4"));
    for (auto* b : {openBtn_, runBtn_, stepBtn_, resetBtn_}) b->setCursor(Qt::PointingHandCursor);

    bl->addWidget(openBtn_);
    bl->addWidget(fileLabel_);
    bl->addWidget(label("Load at", 13, DIM));
    bl->addWidget(loadAt_);
    bl->addStretch();
    bl->addWidget(status_);
    bl->addSpacing(S(10));
    bl->addWidget(runBtn_);
    bl->addWidget(stepBtn_);
    bl->addWidget(resetBtn_);
    root->addWidget(bar);

    connect(openBtn_, &QPushButton::clicked, this, [this] {
        QString path = QFileDialog::getOpenFileName(this, "Open program", QString(),
                                                    "Program files (*.txt);;All files (*)");
        if (!path.isEmpty()) openFile(path);
    });
    connect(runBtn_, &QPushButton::clicked, this, [this] { runAll(); });
    connect(stepBtn_, &QPushButton::clicked, this, [this] { stepPhase(); });
    connect(resetBtn_, &QPushButton::clicked, this, [this] { resetAll(); });
    connect(loadAt_, &QLineEdit::editingFinished, this, [this] { onLoadAtChanged(); });

    // ---------------- middle: memory | bus | CPU | FF ----------------
    auto* mid = new QHBoxLayout;
    mid->setSpacing(S(8));

    // memory panel
    auto* mem = new QFrame;
    mem->setObjectName("mem");
    mem->setStyleSheet(panelStyle("mem", TEAL));
    mem->setMinimumWidth(S(470));
    auto* ml = new QVBoxLayout(mem);
    ml->setContentsMargins(S(16), S(14), S(16), S(12));
    ml->setSpacing(S(8));
    auto* mh = new QHBoxLayout;
    mh->addWidget(chip("MAIN MEMORY · 256 BYTES", TEAL));
    mh->addStretch();
    mh->addWidget(label("Double-click a cell to edit", 11, DIM));
    ml->addLayout(mh);
    auto* grid = new QGridLayout;
    grid->setSpacing(S(3));
    for (int a = 0; a < 256; ++a) {
        cell_[a] = new MemCell(a);
        cell_[a]->setMinimumHeight(S(21));
        connect(cell_[a], &MemCell::edited, this, [this](int ad) { onCellEdited(ad); });
        grid->addWidget(cell_[a], a / 16, a % 16);
    }
    ml->addLayout(grid, 1);
    ml->addWidget(label(QString("<span style='color:%1'>■</span> Program &nbsp;&nbsp; "
                                "<span style='color:%2'>■</span> In the IR now &nbsp;&nbsp; "
                                "<span style='color:%3'>■</span> PC: next to fetch")
                            .arg(TEAL, PINK, YELLOW), 11, DIM));
    mid->addWidget(mem, 9);

    // bus column
    auto* bus = new QVBoxLayout;
    bus->addStretch();
    bus->addWidget(label("BUS", 10, DIM, true), 0, Qt::AlignHCenter);
    bus->addWidget(label("⟶", 30, YELLOW, true), 0, Qt::AlignHCenter);
    bus->addWidget(label("⟵", 30, PINK, true), 0, Qt::AlignHCenter);
    bus->addStretch(2);
    auto* busHolder = new QWidget;
    busHolder->setLayout(bus);
    busHolder->setFixedWidth(S(64));
    mid->addWidget(busHolder);

    // CPU panel
    auto* cpu = new QFrame;
    cpu->setObjectName("cpu");
    cpu->setStyleSheet(panelStyle("cpu", PURPLE));
    auto* cl = new QVBoxLayout(cpu);
    cl->setContentsMargins(S(16), S(14), S(16), S(14));
    cl->setSpacing(S(10));
    cl->addWidget(chip("CPU", PURPLE));

    auto* pcir = new QHBoxLayout;
    pcir->setSpacing(S(10));
    auto bigBox = [&](const char* id, const QString& color, const QString& title, const QString& cap, QLabel*& val) {
        auto* f = new QFrame;
        f->setObjectName(id);
        f->setStyleSheet(QString("QFrame#%1{background:%2;border-radius:%3px;}").arg(id, color).arg(S(12)));
        auto* v = new QVBoxLayout(f);
        v->setContentsMargins(S(14), S(10), S(14), S(10));
        v->setSpacing(S(0));
        v->addWidget(label(title, 11, "#1a1530", true, true));
        val = label("00", 34, "#14102a", true, true);
        v->addWidget(val);
        v->addWidget(label(cap, 11, "#2a2340"));
        pcir->addWidget(f);
    };
    bigBox("pcBox", YELLOW, "PROGRAM COUNTER", "address of the next instruction", pcVal_);
    bigBox("irBox", PINK, "INSTRUCTION REGISTER", "the instruction being run", irVal_);
    cl->addLayout(pcir);

    auto* cu = new QFrame;
    cu->setObjectName("cu");
    cu->setStyleSheet(QString("QFrame#cu{background:%1;border-radius:%2px;}").arg(PURPLE).arg(S(10)));
    auto* cul = new QHBoxLayout(cu);
    cul->setContentsMargins(S(14), S(9), S(14), S(9));
    cul->addWidget(label("CONTROL UNIT · DECODE", 11, "#1a1530", true, true));
    cul->addStretch();
    cuVal_ = label("", 13, "#14102a", true, true);
    cul->addWidget(cuVal_);
    cl->addWidget(cu);

    auto* low = new QHBoxLayout;
    low->setSpacing(S(10));
    auto* alu = new QFrame;
    alu->setObjectName("alu");
    alu->setStyleSheet(QString("QFrame#alu{background:%1;border-radius:%2px;}").arg(ORANGE).arg(S(12)));
    alu->setFixedWidth(S(150));
    auto* al = new QVBoxLayout(alu);
    al->setContentsMargins(S(14), S(10), S(14), S(10));
    al->addWidget(label("ALU", 11, "#2a1400", true, true));
    aluTopL_ = label("", 20, "#2a1400", true, true);
    aluBotL_ = label("", 20, "#2a1400", true, true);
    al->addWidget(aluTopL_);
    al->addWidget(aluBotL_);
    al->addStretch();
    aluFlags_ = label("", 10, "#4a2800", false, true);
    aluFlags_->setWordWrap(true);
    al->addWidget(aluFlags_);
    low->addWidget(alu);

    auto* regs = new QFrame;
    regs->setObjectName("regs");
    regs->setStyleSheet(QString("QFrame#regs{background:#101630;border:%1px solid %2;border-radius:%3px;}")
                            .arg(S(2)).arg(BLUE).arg(S(12)));
    auto* rl = new QVBoxLayout(regs);
    rl->setContentsMargins(S(12), S(10), S(12), S(10));
    rl->setSpacing(S(6));
    rl->addWidget(label("16 REGISTERS", 11, BLUE, true, true));
    auto* rg = new QGridLayout;
    rg->setSpacing(S(6));
    for (int i = 0; i < 16; ++i) {
        auto* f = new QFrame;
        f->setObjectName("reg");
        auto* h = new QHBoxLayout(f);
        h->setContentsMargins(S(8), S(4), S(8), S(4));
        h->addWidget(new QLabel(QString("R%1").arg(i, 0, 16).toUpper()));
        h->addStretch();
        regVal_[i] = new QLabel("00");
        regVal_[i]->setObjectName("rv");
        h->addWidget(regVal_[i]);
        regFrame_[i] = f;
        rg->addWidget(f, i / 4, i % 4);
    }
    rl->addLayout(rg);
    rl->addWidget(label("Blue: read by the ALU. Orange: result written back.", 11, DIM));
    rl->addStretch();
    low->addWidget(regs, 1);
    cl->addLayout(low, 1);
    mid->addWidget(cpu, 11);

    // FF column
    auto* ff = new QVBoxLayout;
    ff->addStretch();
    ff->addWidget(label("FF", 10, GREEN, true), 0, Qt::AlignHCenter);
    ff->addWidget(label("⟶", 30, GREEN, true), 0, Qt::AlignHCenter);
    ff->addStretch(2);
    auto* ffHolder = new QWidget;
    ffHolder->setLayout(ff);
    ffHolder->setFixedWidth(S(58));
    mid->addWidget(ffHolder);
    root->addLayout(mid, 1);

    // ---------------- screen ----------------
    auto* scr = new QFrame;
    scr->setObjectName("scr");
    scr->setStyleSheet(panelStyle("scr", GREEN));
    auto* sl = new QVBoxLayout(scr);
    sl->setContentsMargins(S(16), S(12), S(16), S(10));
    sl->setSpacing(S(6));
    sl->addWidget(chip("SCREEN", GREEN, "#06240f"));
    screen_ = new QPlainTextEdit;
    screen_->setReadOnly(true);
    screen_->setFocusPolicy(Qt::NoFocus);
    screen_->setFixedHeight(S(84));
    screen_->setStyleSheet(QString("QPlainTextEdit{background:#030d05;color:%1;border:%2px solid #14502a;"
                                   "border-radius:%3px;font-family:%4;font-size:%5px;font-weight:bold;padding:%6px;}")
                               .arg(GREEN).arg(S(2)).arg(S(8)).arg(MONO).arg(S(15)).arg(S(4)));
    sl->addWidget(screen_);
    sl->addWidget(label("Writing to address FF prints here. Instruction 3RFF shows register R "
                        "(for example 34FF shows R4).", 11, DIM));
    root->addWidget(scr);

    // ---------------- program cards ----------------
    auto* prog = new QFrame;
    prog->setObjectName("prog");
    prog->setStyleSheet(QString("QFrame#prog{background:#101630;border:%1px solid %2;border-radius:%3px;}")
                            .arg(S(2)).arg(LINE).arg(S(14)));
    auto* pl = new QVBoxLayout(prog);
    pl->setContentsMargins(S(16), S(10), S(16), S(12));
    pl->setSpacing(S(6));
    pl->addWidget(label("PROGRAM", 11, DIM, true, true));
    cardScroll_ = new QScrollArea;
    cardScroll_->setWidgetResizable(true);
    cardScroll_->setFrameShape(QFrame::NoFrame);
    cardScroll_->setFixedHeight(S(112));
    cardScroll_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    cardScroll_->setStyleSheet("QScrollArea{background:transparent;border:none;}"
                               "QScrollArea>QWidget>QWidget{background:transparent;}");
    pl->addWidget(cardScroll_);
    root->addWidget(prog);
}

void MainWindow::rebuildCards() {
    cardHolder_ = new QWidget;
    auto* h = new QHBoxLayout(cardHolder_);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(S(12));
    cards_.clear();
    cardText_.assign(n_, QString());
    cardState_.assign(n_, -1);
    for (int i = 0; i < n_; ++i) {
        auto* c = new QLabel;
        c->setFixedSize(S(230), S(92));
        c->setTextFormat(Qt::RichText);
        cards_.push_back(c);
        h->addWidget(c);
    }
    h->addStretch();
    cardScroll_->setWidget(cardHolder_);   // deletes the previous holder
}

// ============================================================================
//  Loading / reset
// ============================================================================
void MainWindow::setStatus(const QString& text, const QString& color) {
    status_->setText(text);
    status_->setStyleSheet(QString("color:%1;font-family:%2;font-size:%3px;font-weight:bold;background:transparent;")
                               .arg(color, MONO).arg(S(13)));
}

void MainWindow::restoreSnapshot() {
    for (int i = 0; i < 256; ++i) mem_.write(i, snap_[i]);
}

bool MainWindow::loadWords(const std::vector<unsigned short>& words, int start, const QString& name) {
    if (words.empty()) { setStatus("No valid instructions in file", PINK); return false; }
    if (start < 0 || start > 0xFE || start % 2 || start + 2 * int(words.size()) > 256) {
        setStatus("Program does not fit at that address", PINK);
        return false;
    }
    timer_->stop();
    running_ = false;
    runBtn_->setText("Run all");
    words_ = words;
    start_ = start;
    n_ = int(words.size());
    mem_.clear();
    for (int i = 0; i < n_; ++i) {
        mem_.write(start_ + 2 * i, words_[i] >> 8);
        mem_.write(start_ + 2 * i + 1, words_[i] & 0xFF);
    }
    for (int i = 0; i < 256; ++i) snap_[i] = mem_.read(i);
    loadAt_->setText(hx(start_));
    fileLabel_->setText(name);
    rebuildCards();
    resetAll();
    setStatus("Ready - press Step or Run all", GREEN);
    return true;
}

bool MainWindow::openFile(const QString& path) {
    Program prog = Program::parseFile(path.toLocal8Bit().toStdString());   // your parser
    std::vector<unsigned short> words;
    for (Instruction* inst : prog.getCode()) words.push_back(inst->getRaw());
    prog.clear();
    bool ok = false;
    int start = loadAt_->text().toInt(&ok, 16);
    if (!ok) start = 0;
    return loadWords(words, start, QFileInfo(path).fileName());
}

void MainWindow::onLoadAtChanged() {
    bool ok = false;
    int v = loadAt_->text().toInt(&ok, 16);
    if (!ok || v == start_) { loadAt_->setText(hx(start_)); return; }
    if (!loadWords(words_, v, fileLabel_->text())) loadAt_->setText(hx(start_));
}

void MainWindow::resetAll() {
    timer_->stop();
    running_ = false;
    runBtn_->setText("Run all");
    restoreSnapshot();
    cpu_.reset();            // clears registers, PC, IR, halted flag and the screen
    cpu_.jump(start_);
    phase_ = 0;
    irAddr_ = -1;
    irWord_ = 0;
    dispPc_ = start_;
    regRead_ = regWrite_ = 0;
    cuText_.clear();
    aluTop_.clear();
    aluBot_.clear();
    steps_ = 0;
    executed_.assign(n_, 0);
    setStatus("Ready - press Step or Run all", GREEN);
    refresh();
}

void MainWindow::onCellEdited(int addr) {
    bool ok = false;
    QString t = QInputDialog::getText(this, "Edit memory",
                                      QString("New value for address %1 (hex, 00-FF):").arg(hx(addr)),
                                      QLineEdit::Normal, hx(mem_.read(addr)), &ok);
    if (!ok) return;
    unsigned v = t.trimmed().toUInt(&ok, 16);
    if (!ok || v > 0xFF) { setStatus("Invalid value", PINK); return; }
    mem_.write(addr, v);
    snap_[addr] = static_cast<unsigned char>(v);
    refresh();
}

// ============================================================================
//  Execution: fetch -> decode -> execute
// ============================================================================
void MainWindow::stepPhase() {
    if (cpu_.isHalted()) {
        setStatus("Finished - press Reset to run again", YELLOW);
        timer_->stop();
        running_ = false;
        runBtn_->setText("Run all");
        return;
    }
    if (phase_ == 0 || phase_ == 3) doFetch();
    else if (phase_ == 1) doDecode();
    else doExecute();
    refresh();
}

void MainWindow::doFetch() {
    regRead_ = regWrite_ = 0;
    cuText_.clear();
    aluTop_.clear();
    aluBot_.clear();
    int pc = cpu_.getPC();
    if (pc < 0 || pc > 254) {      // outside memory: let the CPU report the error
        irAddr_ = -1;
        doExecute();
        return;
    }
    irAddr_ = pc;
    irWord_ = (mem_.read(pc) << 8) | mem_.read(pc + 1);
    dispPc_ = pc + 2;              // the PC moves past the fetched instruction
    phase_ = 1;
    setStatus(QString("Fetch: read %1 from address %2").arg(hx(irWord_, 4), hx(pc)), CYAN);
}

void MainWindow::doDecode() {
    cuText_ = decodeText(irWord_);
    phase_ = 2;
    setStatus("Decode: the control unit splits the instruction", PURPLE);
}

void MainWindow::doExecute() {
    Dec d = decode(irWord_);
    int a = 0, b = 0;
    if (irAddr_ >= 0 && d.ok) {
        a = cpu_.getReg(d.s);
        b = cpu_.getReg(d.t);
        if (d.op == 0xA) a = cpu_.getReg(d.r);
    }
    cpu_.step();                   // <-- your CPU does the real work here
    ++steps_;
    phase_ = 3;
    dispPc_ = cpu_.getPC();

    if (irAddr_ >= 0 && d.ok) {
        auto bit = [](int i) { return 1u << i; };
        switch (d.op) {
        case 1: case 2: regWrite_ = bit(d.r); break;
        case 3: regRead_ = bit(d.r); break;
        case 4: regRead_ = bit(d.s); regWrite_ = bit(d.t); break;
        case 5: case 6: case 7: case 8: case 9:
            regRead_ = bit(d.s) | bit(d.t);
            regWrite_ = bit(d.r);
            {
                static const char* sym[] = {"", "", "", "", "", "+", "+", "|", "&", "^"};
                unsigned res = cpu_.getReg(d.r);
                aluTop_ = QString("%1 %2 %3").arg(hx(a), sym[d.op], hx(b));
                aluBot_ = "= " + hx(res);
            }
            break;
        case 0xA:
            regRead_ = bit(d.r);
            regWrite_ = bit(d.r);
            aluTop_ = QString("%1 ror %2").arg(hx(a)).arg(d.t);
            aluBot_ = "= " + hx(cpu_.getReg(d.r));
            break;
        case 0xB: regRead_ = bit(d.r) | bit(0); break;
        default: break;
        }
        int row = (irAddr_ - start_) / 2;
        if (irAddr_ >= start_ && (irAddr_ - start_) % 2 == 0 && row < int(executed_.size())) executed_[row] = 1;
    }
    setStatus(QString("Execute: %1").arg(d.ok ? describe(irWord_) : "invalid instruction"), ORANGE);
    finishCheck();
}

void MainWindow::finishCheck() {
    if (!cpu_.isHalted()) return;
    timer_->stop();
    running_ = false;
    runBtn_->setText("Run all");
    if (cpu_.getIR() == 0xC000 && irAddr_ >= 0) setStatus("Program finished (HALT)", GREEN);
    else if (cpu_.getPC() >= 256) setStatus("Error: PC went outside memory", PINK);
    else setStatus(QString("Error: invalid instruction %1 at %2")
                       .arg(hx(cpu_.getIR(), 4), hx(cpu_.getPC() - 2)), PINK);
}

void MainWindow::runAll() {
    if (running_) {                // second click = pause
        timer_->stop();
        running_ = false;
        runBtn_->setText("Run all");
        setStatus("Paused", YELLOW);
        return;
    }
    if (cpu_.isHalted()) resetAll();
    running_ = true;
    runBtn_->setText("Pause");
    timer_->start(90);
}

void MainWindow::onTick() { stepPhase(); }

// ============================================================================
//  Drawing the current state
// ============================================================================
void MainWindow::refresh() {
    // PC / IR / control unit / ALU
    int pc = dispPc_;
    pcVal_->setText(hx(pc & 0xFF));
    irVal_->setText(hx(irWord_, 4));
    cuVal_->setText(cuText_.isEmpty() ? "—" : cuText_);
    aluTopL_->setText(aluTop_.isEmpty() ? "—" : aluTop_);
    aluBotL_->setText(aluBot_);
    aluFlags_->setText(QString("zero flag: %1\ncarry flag: %2")
                           .arg(cpu_.getALU().getZeroFlag() ? 1 : 0)
                           .arg(cpu_.getALU().getCarryFlag() ? 1 : 0));

    // pills
    const char* pc3[] = {CYAN, PURPLE, ORANGE};
    for (int i = 0; i < 3; ++i) {
        bool on = (phase_ == i + 1);
        pill_[i]->setStyleSheet(QString("background:%1;color:%2;border:%3px solid %4;border-radius:%5px;"
                                        "padding:%6px %7px;font-family:%8;font-weight:bold;font-size:%9px;")
                                    .arg(on ? pc3[i] : "transparent", on ? "#0c1022" : pc3[i])
                                    .arg(S(2)).arg(pc3[i]).arg(S(17)).arg(S(7)).arg(S(16)).arg(MONO).arg(S(12)));
    }

    // registers
    for (int i = 0; i < 16; ++i) {
        bool w = (regWrite_ >> i) & 1, r = (regRead_ >> i) & 1;
        QString bg = w ? ORANGE : (r ? BLUE : "#1b2147");
        QString fg = (w || r) ? "#0c1022" : TEXT;
        QString fgName = (w || r) ? "#0c1022" : DIM;
        regFrame_[i]->setStyleSheet(QString("QFrame#reg{background:%1;border-radius:%2px;}"
                                            "QLabel{background:transparent;color:%3;font-family:%4;font-size:%5px;}"
                                            "QLabel#rv{color:%6;font-weight:bold;font-size:%7px;}")
                                        .arg(bg).arg(S(8)).arg(fgName, MONO).arg(S(11)).arg(fg).arg(S(12)));
        regVal_[i]->setText(hx(cpu_.getReg(i)));
    }

    // memory
    bool halted = cpu_.isHalted();
    for (int a = 0; a < 256; ++a) {
        int state = 0;
        if (phase_ >= 1 && irAddr_ >= 0 && (a == irAddr_ || a == irAddr_ + 1)) state = 2;
        else if (!halted && (a == pc || a == pc + 1) && pc < 256) state = 3;
        else if (a >= start_ && a < start_ + 2 * n_) state = 1;
        cell_[a]->setView(mem_.read(a), state);
    }

    // screen
    QString out;
    for (unsigned char v : cpu_.getOutput()) {
        out += hx(v);
        out += QString("   (%1)").arg(int(v));
        if (v >= 32 && v < 127) out += QString("  '%1'").arg(QChar(v));
        out += "\n";
    }
    out += "_";
    if (screen_->toPlainText() != out) {
        screen_->setPlainText(out);
        screen_->verticalScrollBar()->setValue(screen_->verticalScrollBar()->maximum());
    }

    // program cards
    int runningRow = (phase_ >= 1 && irAddr_ >= start_ && (irAddr_ - start_) % 2 == 0) ? (irAddr_ - start_) / 2 : -1;
    int nextRow = (!halted && pc >= start_ && (pc - start_) % 2 == 0) ? (pc - start_) / 2 : -1;
    int focus = -1;
    for (int i = 0; i < n_; ++i) {
        int state = (i == runningRow) ? 1 : (i == nextRow) ? 2 : (executed_[i] ? 0 : 3);
        unsigned w = (mem_.read(start_ + 2 * i) << 8) | mem_.read(start_ + 2 * i + 1);
        static const char* sName[] = {"done", "running", "next", "waiting"};
        QString txt = QString("<div style=\"font-family:%1;font-size:%2px;\">%3 · %4</div>"
                              "<div style=\"font-family:%1;font-size:%5px;font-weight:bold;\">%6</div>"
                              "<div style=\"font-family:%7;font-size:%2px;\">%8</div>")
                          .arg("Consolas,Courier New,monospace").arg(S(12)).arg(hx(start_ + 2 * i), sName[state]).arg(S(22))
                          .arg(hx(w, 4)).arg("Segoe UI,Arial").arg(describe(w).toHtmlEscaped());
        if (txt != cardText_[i]) { cardText_[i] = txt; cards_[i]->setText(txt); }
        if (state != cardState_[i]) {
            cardState_[i] = state;
            QString bg = PANEL, border = LINE, fg = DIM;
            if (state == 0) { border = TEAL; fg = TEXT; }
            else if (state == 1) { bg = PINK; border = PINK; fg = "#1a0a14"; }
            else if (state == 2) { border = YELLOW; fg = YELLOW; }
            cards_[i]->setStyleSheet(QString("background:%1;border:%2px solid %3;border-radius:%4px;color:%5;padding:%6px %7px;")
                                         .arg(bg).arg(S(2)).arg(border).arg(S(12)).arg(fg).arg(S(8)).arg(S(12)));
        }
        if (state == 1 || (state == 2 && focus < 0)) focus = i;
    }
    if (focus >= 0 && cardHolder_) cardScroll_->ensureWidgetVisible(cards_[focus], S(260), 0);
}
