#include "atm.h"
#include <QApplication>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QDialog>
#include <QLocale>
#include <QAbstractItemView>
#include <QColor>
#include <QBrush>
#include <QStringList>

class ATMWindow : public QWidget {
    ATM atm;
    QStackedWidget* pages = nullptr;
    QLineEdit* username = nullptr;
    QLineEdit* password = nullptr;
    QLabel* loginError = nullptr;
    QLabel* welcome = nullptr;
    QLabel* balance = nullptr;
    QLabel* accountName = nullptr;
    QLabel* status = nullptr;
    QLabel* count = nullptr;
    QLabel* empty = nullptr;
    QTableWidget* history = nullptr;

    static QLabel* label(const QString& s, const QString& role = {}) {
        auto* l = new QLabel(s);
        l->setObjectName(role);
        l->setTextFormat(Qt::PlainText);
        return l;
    }
    static QFrame* panel(const QString& role = "panel") {
        auto* f = new QFrame;
        f->setObjectName(role);
        return f;
    }
    static QPushButton* button(const QString& s, const QString& role = {}) {
        auto* b = new QPushButton(s);
        b->setObjectName(role);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    }
    static QString money(long long n) {
        return QLocale(QLocale::English, QLocale::UnitedStates).toString(static_cast<qlonglong>(n));
    }
    static void message(QLabel* target, const QString& s, bool ok = false) {
        target->setText(s);
        target->setStyleSheet(ok ? "color:#72e2b0;" : "color:#ff9b9b;");
    }
    QWidget* loginPage() {
        auto* page = new QWidget;
        auto* layout = new QHBoxLayout(page);
        layout->setContentsMargins(46, 46, 46, 46);
        layout->setSpacing(44);
        auto* left = new QVBoxLayout;
        left->addStretch();
        left->addWidget(label("ATM / DEMO", "brand"));
        auto* title = label("Your money.\nIn your hands.", "hero");
        left->addWidget(title);
        auto* desc = label("An interactive banking simulator built with C++ and Qt.", "sub");
        desc->setWordWrap(true);
        left->addWidget(desc);
        left->addSpacing(24);
        auto* card = panel("bankCard");
        auto* cl = new QVBoxLayout(card);
        cl->setContentsMargins(22, 20, 22, 20);
        cl->addWidget(label("ATM SIMULATOR", "cardSmall"));
        cl->addSpacing(16);
        cl->addWidget(label("••••  ••••  ••••  0001", "cardNumber"));
        cl->addSpacing(12);
        cl->addWidget(label("DEMO ACCOUNT", "cardSmall"));
        left->addWidget(card);
        left->addStretch();
        layout->addLayout(left, 1);

        auto* form = panel();
        auto* fl = new QVBoxLayout(form);
        fl->setContentsMargins(30, 30, 30, 30);
        fl->setSpacing(12);
        fl->addStretch();
        fl->addWidget(label("Welcome back", "heading"));
        fl->addWidget(label("Sign in to your demo account.", "sub"));
        fl->addSpacing(12);
        fl->addWidget(label("Username", "field"));
        username = new QLineEdit;
        username->setPlaceholderText("malik");
        fl->addWidget(username);
        fl->addWidget(label("4-digit PIN", "field"));
        password = new QLineEdit;
        password->setEchoMode(QLineEdit::Password);
        password->setMaxLength(4);
        password->setPlaceholderText("••••");
        fl->addWidget(password);
        loginError = label("");
        loginError->setWordWrap(true);
        fl->addWidget(loginError);
        auto* signIn = button("Sign in", "primary");
        fl->addWidget(signIn);
        fl->addSpacing(12);
        auto* demo = label("Demo accounts\nmalik / 1234     ahmed / 4321     ali / 1000", "sub");
        demo->setWordWrap(true);
        fl->addWidget(demo);
        fl->addStretch();
        layout->addWidget(form, 1);
        connect(signIn, &QPushButton::clicked, this, [this]{ signInAction(); });
        connect(password, &QLineEdit::returnPressed, this, [this]{ signInAction(); });
        return page;
    }

    void signInAction() {
        if (!atm.login(username->text().trimmed().toLower().toStdString(), password->text().toStdString())) {
            message(loginError, "Incorrect username or PIN.");
            password->clear();
            password->setFocus();
            return;
        }
        password->clear();
        loginError->clear();
        status->clear();
        refresh();
        pages->setCurrentIndex(1);
    }

    QWidget* dashboardPage() {
        auto* page = new QWidget;
        auto* layout = new QVBoxLayout(page);
        layout->setContentsMargins(30, 24, 30, 24);
        layout->setSpacing(18);
        auto* top = new QHBoxLayout;
        top->addWidget(label("ATM / DEMO", "brand"));
        top->addStretch();
        auto* logout = button("Sign out", "secondary");
        top->addWidget(logout);
        layout->addLayout(top);
        welcome = label("", "heading");
        layout->addWidget(welcome);

        auto* summary = new QHBoxLayout;
        summary->setSpacing(16);
        auto* card = panel("bankCard");
        auto* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(22, 19, 22, 19);
        cardLayout->addWidget(label("AVAILABLE BALANCE", "cardSmall"));
        balance = label("", "bigBalance");
        cardLayout->addWidget(balance);
        cardLayout->addStretch();
        accountName = label("", "cardSmall");
        cardLayout->addWidget(accountName);
        summary->addWidget(card, 2);

        auto* actionPanel = panel();
        auto* al = new QVBoxLayout(actionPanel);
        al->setContentsMargins(16, 16, 16, 16);
        al->addWidget(label("Quick actions", "section"));
        auto* grid = new QGridLayout;
        grid->setSpacing(9);
        const QStringList names{"Withdraw", "Deposit", "Transfer", "Change PIN"};
        for (int i = 0; i < names.size(); ++i) {
            auto* b = button(names[i], i == 0 ? "primary" : "secondary");
            grid->addWidget(b, i / 2, i % 2);
            connect(b, &QPushButton::clicked, this, [this, i]{ operation(i); });
        }
        al->addLayout(grid);
        summary->addWidget(actionPanel, 2);
        layout->addLayout(summary);

        status = label("");
        status->setWordWrap(true);
        layout->addWidget(status);
        auto* activity = panel();
        auto* av = new QVBoxLayout(activity);
        av->setContentsMargins(18, 16, 18, 16);
        auto* row = new QHBoxLayout;
        row->addWidget(label("Recent activity", "section"));
        row->addStretch();
        count = label("", "sub");
        row->addWidget(count);
        av->addLayout(row);
        history = new QTableWidget(0, 3);
        history->setHorizontalHeaderLabels({"Transaction", "Amount", "Balance"});
        history->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        history->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
        history->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
        history->verticalHeader()->hide();
        history->setEditTriggers(QAbstractItemView::NoEditTriggers);
        history->setSelectionMode(QAbstractItemView::NoSelection);
        history->setShowGrid(false);
        history->setAlternatingRowColors(true);
        av->addWidget(history);
        empty = label("No transactions yet. Choose an action to get started.", "sub");
        av->addWidget(empty);
        layout->addWidget(activity, 1);
        layout->addWidget(label("Educational simulation · balances and PIN changes reset when the app closes.", "sub"));
        connect(logout, &QPushButton::clicked, this, [this]{
            atm.logout();
            username->clear();
            password->clear();
            loginError->clear();
            pages->setCurrentIndex(0);
            username->setFocus();
        });
        return page;
    }

    void refresh() {
        const auto* user = atm.current();
        if (!user) return;
        auto name = QString::fromStdString(user->name);
        welcome->setText("Hello, " + name.left(1).toUpper() + name.mid(1));
        balance->setText(money(user->balance) + " units");
        accountName->setText("ACCOUNT HOLDER  /  " + name.toUpper());
        count->setText(QString::number(static_cast<qlonglong>(user->history.size())) + " transactions");
        empty->setVisible(user->history.empty());
        history->setRowCount(static_cast<int>(user->history.size()));
        int r = 0;
        for (auto it = user->history.rbegin(); it != user->history.rend(); ++it, ++r) {
            history->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(it->description)));
            auto* delta = new QTableWidgetItem((it->change > 0 ? "+" : "") + money(it->change));
            delta->setForeground(QBrush(QColor(it->change > 0 ? "#72e2b0" : "#ff9b9b")));
            history->setItem(r, 1, delta);
            history->setItem(r, 2, new QTableWidgetItem(money(it->balance)));
        }
    }

    void operation(int action) {
        if (!atm.current()) return;
        const QStringList titles{"Withdraw cash", "Deposit cash", "Transfer money", "Change PIN"};
        QDialog dialog(this);
        dialog.setWindowTitle(titles[action]);
        dialog.setMinimumWidth(400);
        auto* dl = new QVBoxLayout(&dialog);
        dl->setContentsMargins(24, 24, 24, 24);
        dl->setSpacing(12);
        dl->addWidget(label(titles[action], "section"));
        QLineEdit* amount = nullptr;
        QLineEdit* oldPin = nullptr;
        QLineEdit* newPin = nullptr;
        QComboBox* recipient = nullptr;
        if (action == 3) {
            dl->addWidget(label("Current PIN", "field"));
            oldPin = new QLineEdit;
            oldPin->setEchoMode(QLineEdit::Password);
            oldPin->setMaxLength(4);
            dl->addWidget(oldPin);
            dl->addWidget(label("New 4-digit PIN", "field"));
            newPin = new QLineEdit;
            newPin->setEchoMode(QLineEdit::Password);
            newPin->setMaxLength(4);
            dl->addWidget(newPin);
        } else {
            if (action == 2) {
                dl->addWidget(label("Recipient", "field"));
                recipient = new QComboBox;
                for (const auto& name : atm.recipients()) recipient->addItem(QString::fromStdString(name));
                dl->addWidget(recipient);
            }
            dl->addWidget(label("Amount (whole units)", "field"));
            amount = new QLineEdit;
            amount->setPlaceholderText("500");
            dl->addWidget(amount);
        }
        auto* error = label("");
        error->setWordWrap(true);
        dl->addWidget(error);
        auto* controls = new QHBoxLayout;
        auto* cancel = button("Cancel", "secondary");
        auto* confirm = button("Confirm", "primary");
        controls->addWidget(cancel);
        controls->addWidget(confirm);
        dl->addLayout(controls);
        connect(cancel, &QPushButton::clicked, &dialog, &QDialog::reject);
        connect(confirm, &QPushButton::clicked, &dialog, [&]{
            bool ok = false;
            if (action == 3) {
                ok = atm.changePassword(oldPin->text().toStdString(), newPin->text().toStdString());
                if (!ok) { message(error, "Check your current PIN and enter exactly four digits."); return; }
            } else {
                bool parsed = false;
                long long value = amount->text().toLongLong(&parsed);
                if (!parsed || value <= 0) { message(error, "Enter a positive whole number."); return; }
                if (action == 0) ok = atm.withdraw(value);
                else if (action == 1) ok = atm.deposit(value);
                else ok = atm.transfer(recipient->currentText().toStdString(), value);
                if (!ok) { message(error, "Unable to complete operation. Check amount and available balance."); return; }
            }
            refresh();
            message(status, titles[action] + " — completed successfully.", true);
            dialog.accept();
        });
        dialog.exec();
    }
public:
    ATMWindow() {
        setWindowTitle("ATM Studio | Banking Simulator");
        resize(1040, 720);
        setMinimumSize(820, 620);
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        pages = new QStackedWidget;
        pages->addWidget(loginPage());
        pages->addWidget(dashboardPage());
        layout->addWidget(pages);
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(R"(
        QWidget { background:#101a20; color:#e8f0ef; font: 14px "Segoe UI"; }
        QDialog { background:#17262d; }
        QFrame#panel { background:#192930; border:1px solid #2c4148; border-radius:15px; }
        QFrame#bankCard { background:#16483f; border:1px solid #368072; border-radius:17px; }
        QLabel { background:transparent; border:none; }
        QLabel#brand { color:#84e7c1; font-size:15px; font-weight:700; }
        QLabel#hero { font-size:42px; font-weight:700; }
        QLabel#heading { font-size:30px; font-weight:700; }
        QLabel#section { font-size:19px; font-weight:600; }
        QLabel#sub { color:#a0b7bb; font-size:13px; }
        QLabel#field { color:#c6d9d7; font-weight:600; }
        QLabel#cardSmall { color:#c2efdf; font-size:12px; font-weight:600; }
        QLabel#cardNumber { font-size:23px; font-weight:600; color:#effff9; }
        QLabel#bigBalance { font-size:36px; font-weight:700; color:#effff9; }
        QLineEdit, QComboBox { background:#102027; border:1px solid #3b555b; border-radius:8px; padding:10px; selection-background-color:#35836d; min-height:20px; }
        QLineEdit:focus, QComboBox:focus { border:1px solid #84e7c1; }
        QComboBox QAbstractItemView { background:#192930; color:#e8f0ef; selection-background-color:#326557; }
        QPushButton { border-radius:8px; padding:10px 15px; font-weight:600; min-height:24px; }
        QPushButton#primary { background:#84e7c1; color:#10352c; border:1px solid #84e7c1; }
        QPushButton#primary:hover { background:#a3f2d4; }
        QPushButton#secondary { background:#22383e; color:#e8f0ef; border:1px solid #3b555b; }
        QPushButton#secondary:hover { background:#304c51; }
        QTableWidget { background:#16272e; alternate-background-color:#1e3037; border:none; border-radius:5px; }
        QTableWidget::item { padding:6px; }
        QHeaderView::section { background:#243a41; color:#b7cdcd; border:0; padding:8px; font-weight:600; }
    )");
    ATMWindow window;
    window.show();
    return app.exec();
}
