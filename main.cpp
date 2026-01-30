#include <QtWidgets>
#include <QFile>
#include <QTextStream>
#include <QVector>
#include <QDebug>

class LoginWindow;
class MainMenu;
class AddCarDialog;
class BookCarDialog;

QVector<QString> getAlltheCarDetails() {
    QVector<QString> getData;
    QFile file("carData.txt");
    
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine();
            getData.append(line);
            qDebug() << line;
        }
    }
    file.close();
    return getData;
}

// Add Car Dialog
class AddCarDialog : public QDialog {
    Q_OBJECT
    
private:
    QLineEdit *carnoLineEdit;
    QLineEdit *brandLineEdit;
    QLineEdit *fareLineEdit;
    QListWidget *carTypeListWidget;
    
public:
    AddCarDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Add Car");
        setFixedSize(780, 488);
        setStyleSheet("background-color: #2c3e50;");
        
        // Title
        QLabel *titleLabel = new QLabel("Add Car", this);
        titleLabel->setStyleSheet("color: white; font-size: 26px; font-weight: bold;");
        titleLabel->setGeometry(270, 30, 231, 41);
        
        // Car Number
        QLabel *carnoLabel = new QLabel("Car No", this);
        carnoLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        carnoLabel->setGeometry(480, 110, 81, 41);
        
        carnoLineEdit = new QLineEdit(this);
        carnoLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        carnoLineEdit->setGeometry(570, 110, 171, 31);
        
        // Brand
        QLabel *brandLabel = new QLabel("Brand", this);
        brandLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        brandLabel->setGeometry(480, 160, 81, 41);
        
        brandLineEdit = new QLineEdit(this);
        brandLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        brandLineEdit->setGeometry(570, 160, 171, 31);
        
        // Car Type
        QLabel *carTypeLabel = new QLabel("Car Type", this);
        carTypeLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        carTypeLabel->setGeometry(460, 210, 111, 41);
        
        carTypeListWidget = new QListWidget(this);
        carTypeListWidget->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px;");
        carTypeListWidget->setGeometry(570, 220, 171, 31);
        carTypeListWidget->addItem("Mini");
        carTypeListWidget->addItem("Sedan");
        carTypeListWidget->addItem("SUV");
        carTypeListWidget->addItem("Premium");
        
        // Fare
        QLabel *fareLabel = new QLabel("Fare", this);
        fareLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        fareLabel->setGeometry(490, 270, 81, 41);
        
        fareLineEdit = new QLineEdit(this);
        fareLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        fareLineEdit->setGeometry(570, 270, 171, 31);
        
        // Exit Button
        QPushButton *exitButton = new QPushButton("Exit", this);
        exitButton->setStyleSheet("background-color: grey; border-radius: 10px; color: black; font-size: 10px;");
        exitButton->setGeometry(530, 350, 91, 31);
        connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
        
        // Add Car Button
        QPushButton *addCarButton = new QPushButton("Add Car", this);
        addCarButton->setStyleSheet("background-color: green; border-radius: 10px; color: black; font-size: 10px;");
        addCarButton->setGeometry(650, 350, 91, 31);
        connect(addCarButton, &QPushButton::clicked, this, &AddCarDialog::onAddCarClicked);
    }
    
private slots:
    void onAddCarClicked() {
        QVector<QString> carData;
        carData.append(carnoLineEdit->text());
        carData.append(brandLineEdit->text());
        carData.append(fareLineEdit->text());
        
        QListWidgetItem *selectedCarType = carTypeListWidget->currentItem();
        if(selectedCarType) {
            carData.append(selectedCarType->text());
        } else {
            QMessageBox::warning(this, "Warning", "Please select a car type!");
            return;
        }
        
        // Store car data into file
        QFile file("carData.txt");
        if(file.open(QIODevice::Append | QIODevice::Text)) {
            QTextStream stream(&file);
            for(int i=0; i<carData.size(); i++) {
                stream << carData[i] << " ";
            }
            stream << "\n";
        }
        file.close();
        
        qDebug() << "Data written into file successfully";
        QMessageBox::information(this, "Success", "Car added successfully!");
        
        // Clear fields
        carnoLineEdit->clear();
        brandLineEdit->clear();
        fareLineEdit->clear();
        carTypeListWidget->setCurrentRow(-1);
    }
};

// Book Car Dialog
class BookCarDialog : public QDialog {
    Q_OBJECT
    
private:
    QLineEdit *nameLineEdit;
    QLineEdit *ageLineEdit;
    QLineEdit *pickupLineEdit;
    QLineEdit *destinationLineEdit;
    QRadioButton *maleRadioButton;
    QRadioButton *femaleRadioButton;
    QListWidget *selectCarListWidget;
    
public:
    BookCarDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Book Car");
        setFixedSize(806, 520);
        setStyleSheet("background-color: #2c3e50;");
        
        // Title
        QLabel *titleLabel = new QLabel("Book Car", this);
        titleLabel->setStyleSheet("color: white; font-size: 26px; font-weight: bold;");
        titleLabel->setGeometry(280, 20, 231, 41);
        
        // Name
        QLabel *nameLabel = new QLabel("Name", this);
        nameLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        nameLabel->setGeometry(500, 70, 81, 41);
        
        nameLineEdit = new QLineEdit(this);
        nameLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        nameLineEdit->setGeometry(590, 70, 171, 31);
        
        // Age
        QLabel *ageLabel = new QLabel("Age", this);
        ageLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        ageLabel->setGeometry(500, 110, 81, 41);
        
        ageLineEdit = new QLineEdit(this);
        ageLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        ageLineEdit->setGeometry(590, 110, 171, 31);
        
        // Gender Radio Buttons
        maleRadioButton = new QRadioButton("Male", this);
        maleRadioButton->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        maleRadioButton->setGeometry(550, 170, 97, 22);
        maleRadioButton->setChecked(true);
        
        femaleRadioButton = new QRadioButton("Female", this);
        femaleRadioButton->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        femaleRadioButton->setGeometry(660, 170, 101, 22);
        
        // Pickup Point
        QLabel *pickLabel = new QLabel("Pickup point", this);
        pickLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        pickLabel->setGeometry(440, 210, 141, 41);
        
        pickupLineEdit = new QLineEdit(this);
        pickupLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        pickupLineEdit->setGeometry(590, 210, 171, 31);
        
        // Destination
        QLabel *destinationLabel = new QLabel("Destination", this);
        destinationLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        destinationLabel->setGeometry(440, 250, 141, 41);
        
        destinationLineEdit = new QLineEdit(this);
        destinationLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        destinationLineEdit->setGeometry(590, 250, 171, 31);
        
        // Select Car
        QLabel *selectCarLabel = new QLabel("Select car", this);
        selectCarLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        selectCarLabel->setGeometry(480, 280, 111, 41);
        
        selectCarListWidget = new QListWidget(this);
        selectCarListWidget->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px;");
        selectCarListWidget->setGeometry(590, 290, 171, 121);
        
        // Load available cars
        loadAvailableCars();
        
        // Exit Button
        QPushButton *exitButton = new QPushButton("Exit", this);
        exitButton->setStyleSheet("background-color: grey; border-radius: 10px; color: black; font-size: 10px;");
        exitButton->setGeometry(540, 450, 91, 31);
        connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
        
        // Book Car Button
        QPushButton *bookCarButton = new QPushButton("Book Car", this);
        bookCarButton->setStyleSheet("background-color: green; border-radius: 10px; color: black; font-size: 10px;");
        bookCarButton->setGeometry(660, 450, 91, 31);
        connect(bookCarButton, &QPushButton::clicked, this, &BookCarDialog::onBookCarClicked);
    }
    
    void loadAvailableCars() {
        selectCarListWidget->clear();
        QVector<QString> carData = getAlltheCarDetails();
        for(int i=0; i<carData.size(); i++) {
            selectCarListWidget->addItem(carData[i]);
        }
    }
    
private slots:
    void onBookCarClicked() {
        // Validate inputs
        if(nameLineEdit->text().isEmpty() || ageLineEdit->text().isEmpty() ||
           pickupLineEdit->text().isEmpty() || destinationLineEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Warning", "Please fill all fields!");
            return;
        }
        
        if(!selectCarListWidget->currentItem()) {
            QMessageBox::warning(this, "Warning", "Please select a car!");
            return;
        }
        
        QVector<QString> bookCarDetails;
        bookCarDetails.append(nameLineEdit->text());
        bookCarDetails.append(ageLineEdit->text());
        bookCarDetails.append(pickupLineEdit->text());
        bookCarDetails.append(destinationLineEdit->text());
        
        if(maleRadioButton->isChecked()) {
            bookCarDetails.append("male");
        } else {
            bookCarDetails.append("female");
        }
        
        QListWidgetItem *selectedCar = selectCarListWidget->currentItem();
        QString selectedCarDetails = selectedCar->text();
        bookCarDetails.append(selectedCarDetails);
        
        // Store booking data into file
        QFile file("bookCarData.txt");
        if(file.open(QIODevice::Append | QIODevice::Text)) {
            QTextStream stream(&file);
            for(int i=0; i<bookCarDetails.size(); i++) {
                stream << bookCarDetails[i] << " ";
            }
            stream << "\n";
        }
        file.close();
        
        // Remove booked car from available cars
        QModelIndex currentIndex = selectCarListWidget->currentIndex();
        int currentRow = currentIndex.row();
        
        QVector<QString> allcarData = getAlltheCarDetails();
        allcarData.remove(currentRow);
        
        // Rewrite all car data into carData.txt
        QFile file2("carData.txt");
        if(file2.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&file2);
            for(int i=0; i<allcarData.size(); i++) {
                stream << allcarData[i] << "\n";
            }
        }
        file2.close();
        
        QMessageBox::information(this, "Booking Status", "Booking Successful!");
        
        // Clear fields and reload cars
        nameLineEdit->clear();
        ageLineEdit->clear();
        pickupLineEdit->clear();
        destinationLineEdit->clear();
        maleRadioButton->setChecked(true);
        loadAvailableCars();
    }
};

// Main Menu Dialog
class MainMenu : public QDialog {
    Q_OBJECT
    
private:
    AddCarDialog *addCarDlg;
    BookCarDialog *bookCarDlg;
    
public:
    MainMenu(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("Main Menu");
        setFixedSize(719, 492);
        setStyleSheet("background-color: #2c3e50;");
        
        addCarDlg = nullptr;
        bookCarDlg = nullptr;
        
        // Title
        QLabel *titleLabel = new QLabel("Car Booking", this);
        titleLabel->setStyleSheet("color: white; font-size: 26px; font-weight: bold;");
        titleLabel->setGeometry(251, 40, 231, 41);
        
        // Add Car Button
        QPushButton *addCarButton = new QPushButton("Add Car", this);
        addCarButton->setStyleSheet("background-color: orange; border-radius: 10px; color: white; font-size: 10px;");
        addCarButton->setGeometry(510, 210, 111, 41);
        connect(addCarButton, &QPushButton::clicked, this, &MainMenu::onAddCarClicked);
        
        // Book Car Button
        QPushButton *bookCarButton = new QPushButton("Book Car", this);
        bookCarButton->setStyleSheet("background-color: purple; border-radius: 10px; color: white; font-size: 10px;");
        bookCarButton->setGeometry(510, 280, 111, 41);
        connect(bookCarButton, &QPushButton::clicked, this, &MainMenu::onBookCarClicked);
        
        // Exit Button
        QPushButton *exitButton = new QPushButton("Exit", this);
        exitButton->setStyleSheet("background-color: grey; border-radius: 10px; color: black; font-size: 10px;");
        exitButton->setGeometry(600, 420, 71, 21);
        connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
    }
    
    ~MainMenu() {
        if(addCarDlg) delete addCarDlg;
        if(bookCarDlg) delete bookCarDlg;
    }
    
private slots:
    void onAddCarClicked() {
        if(!addCarDlg) {
            addCarDlg = new AddCarDialog(this);
        }
        addCarDlg->show();
    }
    
    void onBookCarClicked() {
        if(!bookCarDlg) {
            bookCarDlg = new BookCarDialog(this);
        }
        bookCarDlg->loadAvailableCars(); // Refresh car list
        bookCarDlg->show();
    }
};

// Login Window
class LoginWindow : public QMainWindow {
    Q_OBJECT
    
private:
    QLineEdit *useridLineEdit;
    QLineEdit *passwordLineEdit;
    MainMenu *mainMenuDlg;
    
public:
    LoginWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Car Booking - Login");
        setFixedSize(758, 472);
        
        QWidget *centralWidget = new QWidget(this);
        centralWidget->setStyleSheet("background-color: #34495e;");
        setCentralWidget(centralWidget);
        
        mainMenuDlg = nullptr;
        
        // Title
        QLabel *titleLabel = new QLabel("Car Booking", centralWidget);
        titleLabel->setStyleSheet("color: white; font-size: 26px; font-weight: bold;");
        titleLabel->setGeometry(250, 24, 231, 41);
        
        // User ID
        QLabel *userIDLabel = new QLabel("userid", centralWidget);
        userIDLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        userIDLabel->setGeometry(430, 190, 81, 41);
        
        useridLineEdit = new QLineEdit(centralWidget);
        useridLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        useridLineEdit->setGeometry(510, 190, 171, 31);
        
        // Password
        QLabel *passwordLabel = new QLabel("password", centralWidget);
        passwordLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
        passwordLabel->setGeometry(400, 240, 101, 41);
        
        passwordLineEdit = new QLineEdit(centralWidget);
        passwordLineEdit->setStyleSheet("background-color: transparent; border: 2px solid grey; color: white; font-size: 12px; padding: 5px;");
        passwordLineEdit->setEchoMode(QLineEdit::Password);
        passwordLineEdit->setGeometry(510, 240, 171, 31);
        
        // Exit Button
        QPushButton *exitButton = new QPushButton("Exit", centralWidget);
        exitButton->setStyleSheet("background-color: grey; border-radius: 10px; color: black; font-size: 10px;");
        exitButton->setGeometry(449, 314, 91, 31);
        connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
        
        // Login Button
        QPushButton *loginButton = new QPushButton("Login", centralWidget);
        loginButton->setStyleSheet("background-color: green; border-radius: 10px; color: black; font-size: 10px;");
        loginButton->setGeometry(570, 314, 91, 31);
        connect(loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    }
    
    ~LoginWindow() {
        if(mainMenuDlg) delete mainMenuDlg;
    }
    
private slots:
    void onLoginClicked() {
        QString userid = useridLineEdit->text();
        QString password = passwordLineEdit->text();
        
        if(userid == "admin") {
            if(password == "admin123") {
                if(!mainMenuDlg) {
                    mainMenuDlg = new MainMenu();
                }
                mainMenuDlg->show();
                this->close();
            } else {
                QMessageBox::information(this, "Authentication", "Incorrect Password !!!");
            }
        } else {
            QMessageBox::information(this, "Authentication", "Incorrect UserID !!!");
        }
    }
};

// Main function
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    LoginWindow loginWindow;
    loginWindow.show();
    
    return app.exec();
}

#include "main.moc"
