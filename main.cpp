#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <QGroupBox>
#include <QRandomGenerator>
#include <QVector>
#include <QFont>

struct Question { QString text; QStringList options; int answer; };
struct Student { QString name, father; int roll=0; };

const QVector<Question> cppBank = {
 {"C++ is a?", {"Programming language","Urdu language","English language","None of these"},0},
 {"What is the correct entry point of a standard C++ program?", {"void main()","int main()","float main()","None of these"},1},
 {"Which symbol is used for a single-line comment in C++?", {"/* */","__","//","##"},2},
 {"Which character is used to terminate a statement?", {":",".",",",";"},3},
 {"Which of the following is a valid variable name?", {"2ndplayer","student_age","my-variable","int"},1},
 {"Which data type stores a single character?", {"char","int","string","float"},0},
 {"Which data type stores TRUE or FALSE?", {"bit","binary","short","bool"},3},
 {"Which data type is normally used to store a whole number?", {"double","int","char","void"},1},
 {"Which operator is used with cout to display output?", {">>","<<","-->","=="},1},
 {"What is the result of 17 % 5?", {"3","3.4","5","2"},3}
};
const QVector<Question> ictBank = {
 {"What does ICT stand for?", {"Information and Communication Technology","Internet and Computer Technology","Information and Computer Training","International Communication Technique"},0},
 {"Which device is used to enter text into a computer?", {"Monitor","Keyboard","Printer","Speaker"},1},
 {"Which of the following is an output device?", {"Mouse","Keyboard","Monitor","Scanner"},2},
 {"What is the full form of CPU?", {"Central Processing Unit","Computer Personal Unit","Central Program Utility","Control Processing User"},0},
 {"Which device connects a computer to a network?", {"Printer","Scanner","Speaker","Network Interface Card"},3},
 {"Which of the following is an operating system?", {"Google","Windows","Facebook","YouTube"},1},
 {"What is the main function of RAM?", {"Permanent storage","Printing documents","Temporary data storage","Connecting to the internet"},2},
 {"Which software is used to browse websites?", {"Web browser","Calculator","Paint","Notepad"},0},
 {"What does WWW stand for?", {"World Wide Web","World Web Window","Wide World Website","Web World Work"},0},
 {"Which technology is used to send electronic messages?", {"Scanner","Printer","Keyboard","Email"},3}
};

class QuizWindow : public QMainWindow {
 Student student; QVector<Question> quiz; QString subject; int current=0, marks=0;
 QWidget *page=nullptr; QLineEdit *name=nullptr,*father=nullptr; QSpinBox *roll=nullptr; QComboBox *subjectBox=nullptr;
 QLabel *progress=nullptr,*questionText=nullptr; QButtonGroup *answers=nullptr; QVector<QRadioButton*> radios; QPushButton *next=nullptr;
 void setPage(QWidget *w){ if(page) page->deleteLater(); page=w; setCentralWidget(page); }
 QLabel *title(const QString &s){ auto *l=new QLabel(s); QFont f=l->font(); f.setPointSize(22); f.setBold(true); l->setFont(f); l->setAlignment(Qt::AlignCenter); l->setStyleSheet("color:#62e879;"); return l; }
 void theme(){ setStyleSheet(R"(
 QWidget{background:#101510;color:#e8f1e9;font-size:14px}
 QGroupBox{background:#18231a;border:2px solid #347d43;border-radius:9px;margin-top:13px;padding:14px;font-weight:bold}
 QGroupBox::title{color:#65e879;subcontrol-origin:margin;left:12px;padding:0 5px}
 QLineEdit,QSpinBox,QComboBox{background:#080d09;color:#f0fff2;border:1px solid #438d50;border-radius:5px;padding:8px}
 QComboBox QAbstractItemView{background:#18231a;color:#f0fff2;selection-background-color:#26743a}
 QPushButton{background:#237a38;color:white;border:1px solid #55c96b;border-radius:7px;padding:10px 16px;font-weight:bold}
 QPushButton:hover{background:#319b4a}
 QRadioButton{spacing:10px;padding:5px}
 QRadioButton::indicator{width:17px;height:17px}
 QRadioButton::indicator:unchecked{border:2px solid #69bb77;border-radius:9px;background:#080d09}
 QRadioButton::indicator:checked{border:5px solid #65e879;border-radius:9px;background:#eaffed}
 )"); }
 void startPage(){
  auto *w=new QWidget; auto *v=new QVBoxLayout(w); v->setContentsMargins(45,35,45,35); v->setSpacing(18);
  v->addStretch(); v->addWidget(title("RANDOM QUIZ SYSTEM")); v->addWidget(title("Welcome!"));
  auto *box=new QGroupBox("Student Information"); auto *f=new QFormLayout(box);
  name=new QLineEdit; name->setPlaceholderText("Enter your full name");
  father=new QLineEdit; father->setPlaceholderText("Enter your father's name");
  roll=new QSpinBox; roll->setRange(1,999999999);
  subjectBox=new QComboBox; subjectBox->addItems({"C++","ICT"});
  f->addRow("Student name:",name); f->addRow("Father name:",father); f->addRow("Roll number:",roll); f->addRow("Quiz subject:",subjectBox);
  auto *b=new QPushButton("Start Quiz"); b->setMinimumHeight(44); connect(b,&QPushButton::clicked,this,[this]{begin();});
  v->addWidget(box); v->addWidget(b); auto *note=new QLabel("10 multiple-choice questions. Select an answer for each question."); note->setAlignment(Qt::AlignCenter); v->addWidget(note); v->addStretch(); setPage(w);
 }
 void begin(){
  student.name=name->text().trimmed(); student.father=father->text().trimmed(); student.roll=roll->value();
  if(student.name.isEmpty()||student.father.isEmpty()){QMessageBox::warning(this,"Missing Information","Enter student name and father's name.");return;}
  subject=subjectBox->currentText(); quiz=(subject=="C++")?cppBank:ictBank;
  for(int i=quiz.size()-1;i>0;--i){int j=QRandomGenerator::global()->bounded(i+1);quiz.swapItemsAt(i,j);}
  current=0;marks=0;quizPage();showQuestion();
 }
 void quizPage(){
  auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->setContentsMargins(45,30,45,30);v->setSpacing(18);
  v->addWidget(title(subject+" QUIZ"));progress=new QLabel;progress->setAlignment(Qt::AlignCenter);v->addWidget(progress);
  auto *box=new QGroupBox("Question");auto *qv=new QVBoxLayout(box);questionText=new QLabel;questionText->setWordWrap(true);questionText->setMinimumHeight(75);QFont qf=questionText->font();qf.setPointSize(15);qf.setBold(true);questionText->setFont(qf);qv->addWidget(questionText);
  answers=new QButtonGroup(this);answers->setExclusive(true);radios.clear();
  for(int i=0;i<4;++i){auto *r=new QRadioButton;answers->addButton(r,i);radios.append(r);qv->addWidget(r);}
  next=new QPushButton;next->setMinimumHeight(44);connect(next,&QPushButton::clicked,this,[this]{submit();});
  v->addWidget(box,1);v->addWidget(next);setPage(w);
 }
 void showQuestion(){
  const auto &q=quiz[current];progress->setText(QString("Question %1 of %2").arg(current+1).arg(quiz.size()));questionText->setText(q.text);
  answers->setExclusive(false);for(int i=0;i<4;++i){radios[i]->setText(QString("%1) %2").arg(QChar('a'+i)).arg(q.options[i]));radios[i]->setChecked(false);}answers->setExclusive(true);
  next->setText(current==quiz.size()-1?"Finish Quiz":"Next Question");
 }
 void submit(){
  int chosen=answers->checkedId();if(chosen<0){QMessageBox::information(this,"Choose an Answer","Select an option before continuing.");return;}
  if(chosen==quiz[current].answer)++marks;++current;if(current<quiz.size())showQuestion();else resultPage();
 }
 void resultPage(){
  double pct=marks*100.0/quiz.size();auto *w=new QWidget;auto *v=new QVBoxLayout(w);v->setContentsMargins(45,35,45,35);v->addStretch();v->addWidget(title("QUIZ RESULT"));
  auto *box=new QGroupBox("Student Result");auto *f=new QFormLayout(box);
  auto add=[f](const QString &k,const QString &val){auto *l=new QLabel(val);l->setStyleSheet("font-weight:bold;color:#62e879");f->addRow(k,l);};
  add("Student name:",student.name);add("Father name:",student.father);add("Roll number:",QString::number(student.roll));add("Subject:",subject);
  add("Obtained marks:",QString("%1 / %2").arg(marks).arg(quiz.size()));add("Percentage:",QString::number(pct,'f',1)+"%");add("Status:",pct>=50?"PASS":"FAIL");
  auto *again=new QPushButton("Take Another Quiz");connect(again,&QPushButton::clicked,this,[this]{startPage();});
  auto *exit=new QPushButton("Exit");connect(exit,&QPushButton::clicked,this,[this]{close();});
  v->addWidget(box);v->addWidget(again);v->addWidget(exit);v->addStretch();setPage(w);
 }
public:
 QuizWindow(){setWindowTitle("Random Quiz System");resize(850,620);theme();startPage();}
};

int main(int argc,char *argv[]){QApplication app(argc,argv);QuizWindow w;w.show();return app.exec();}
