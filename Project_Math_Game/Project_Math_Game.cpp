// Project_Math_Game.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include<iostream>//علشان cin ,cout
#include<cstdlib>//علشان دالتي rand & srand
#include<ctime>//علشان دالة time
using namespace std;//لتجنب كتابة std::
//مستويات اللعبة
enum en_questions_level{easylevel =1,medlevel=2,hardlevel =3,mixlevel=4};
//لأنواع العمليات الحسابية
enum en_operation_type{add =1,sub =2,mult =3,divi =4,mixop =5};
//ممعلومات السؤال الواحد
struct st_question{
	int number1 = 0;
	int number2 = 0;
	en_operation_type  operation_type;
	en_questions_level questions_level;
	int correct_answer = 0;
	int player_answer = 0;
	bool answer_result = false;
};
//معلومات الإختبار كامل
struct st_quizz{
	st_question question_list[100];
	short number_of_questions;
	en_questions_level questions_level;
	en_operation_type  op_type;
	short number_of_wrong_answers = 0;
	short number_of_right_answers = 0;
	bool is_pass = false;
};
//لمسح الشاشة وجعل الخلفية سوداء 
void reset_screen() {
	system("cls");
	system("color 0F");
}
//تأخذ من المستخدم عدد مرات اللعب في الجولة الواحدة
short read_how_many_questions() {
	short number_of_questions = 0;
	do {
		cout << "How many questions do you want to answer ? ";
		cin >> number_of_questions;
	} while (number_of_questions < 1 || number_of_questions > 10);
	return number_of_questions;
}
//ترجع لي مستوى اللعب الذي يريده المستخدم
en_questions_level read_questions_level() {
	short questions_level = 0;
	do {
		cout << " please enter questions level easy:[1],med:[2],hard:[3],mix:[4]" << endl;
		cin >> questions_level;
	} while (questions_level < 1 || questions_level > 4);
	return (en_questions_level) questions_level;
}
//ترجع لي نوع العملية الذي يريدها المستخدم
en_operation_type read_op_type() {
	short op_type = 0;
	do {
		cout << "Please enter operation type: add:[1], sub:[2], mult:[3], divi:[4], mix:[5]\n";
		cin >> op_type;
	} while (op_type < 1 || op_type > 5);
	return (en_operation_type)op_type;
}
//لتوليد ارقام ضمن نطاق معين
int random_number(int from , int to){
	int rand_num;
	rand_num = rand() % (to - from +1) + from;
	return rand_num;
}
//لتوليد عملية عشوائيًا
en_operation_type get_random_operation_type(){
	int op = random_number(1, 4);
	return (en_operation_type)op;
}
// إيجاد ناتج العمليات الحسابية 
float simple_calculator(int num1,int num2,en_operation_type operation_type){
	switch(operation_type){
	case en_operation_type::add:
		return num1 + num2;
	case en_operation_type::sub:
		return num1 - num2;
	case en_operation_type::mult:
		return num1 * num2;
	case en_operation_type::divi:
		return num1 / num2;
	default :
		cout << "oops! that's not valid option *_*\n";
	}
}
//تولد لي السؤال
st_question generate_question(en_questions_level questions_level,en_operation_type operation_type){
	st_question question;
	if (questions_level == en_questions_level::mixlevel) {
		questions_level = (en_questions_level)random_number(1,3);
	}
	if (operation_type == en_operation_type::mixop) {
		operation_type = get_random_operation_type();
	}
	question.operation_type = operation_type;
	switch (questions_level){
	case en_questions_level::easylevel:
		question.number1 = random_number(1,10);
		question.number2 = random_number(1, 10);
		question.correct_answer = simple_calculator(question.number1, question.number2, question.operation_type);
		question.questions_level = questions_level;
		return question;
	case en_questions_level::medlevel:
		question.number1 = random_number(10, 50);
		question.number2 = random_number(10, 50);   
		question.correct_answer = simple_calculator(question.number1, question.number2, question.operation_type);
		question.questions_level = questions_level;
		return question;
	case en_questions_level::hardlevel:
		question.number1 = random_number(50, 100);
		question.number2 = random_number(50, 100);
		question.correct_answer =         simple_calculator(question.number1, question.number2, question.operation_type);
		question.questions_level = questions_level;
		return question;
	}
}
//لتخزين الأسئلة في المصفوفة
 void generate_quizz_questions(st_quizz & quizz){
	 for (int question = 0; question < quizz.number_of_questions;question++) {
		 quizz.question_list[question] = generate_question(quizz.questions_level, quizz.op_type);
	 }
 }
 //تعطيني الرموز نفسها
 string get_op_type_symbol(en_operation_type op_type){
	 switch (op_type) {
	 case en_operation_type::add:
		 return "+";
	 case en_operation_type::sub:
		 return "-";
	 case en_operation_type::mult:
		 return "*";
	 case en_operation_type::divi:
		 return "/";
	 default:
		 return "mix";
 }
 }
 //لطباعة السؤال الواحد
 void print_the_question(st_quizz& quizz , short question_number) {
	 cout << "question [" << question_number + 1 << "/"<<quizz.number_of_questions<<"]\n";
	 cout << quizz.question_list[question_number].number1 << endl;
	 cout << quizz.question_list[question_number].number2;
	 cout << get_op_type_symbol(quizz.question_list[question_number].operation_type)<<endl;
	 cout << "--------------------\n";
 }
 //لقراءة جواب المستحدم
 int read_question_answer() {
	 int answer = 0;
	 cin >> answer;
	 return answer;
 }
 //تلوين الشاشة اخضر في حالة الفوز واحمر + صفارة في حالة الخسارة
 void set_screen_color(bool right)
 {
	 if (right)
		 system("color 2F"); 
	 else
	 {
		 system("color 4F"); 
		 cout << "\a";  
	 }
 }
//لطباعة الإجابة الصحيحة
 void correct_the_question_answer(st_quizz& quizz,short question_number){
 if (quizz.question_list[question_number].player_answer != quizz.question_list[question_number].correct_answer) {
	 quizz.question_list[question_number].answer_result = false;
	 quizz.number_of_wrong_answers++;
	 cout << "Wrong Answer \n";
	 cout << "the right answer is : ";
	 cout << quizz.question_list[question_number].correct_answer << endl;
 }
 else
 {
	 quizz.question_list[question_number].answer_result = true;
	 quizz.number_of_right_answers++;
	 cout << "right answer \n";
 }
 cout << endl;
 set_screen_color(quizz.question_list[question_number].answer_result);
 }
 //لإنتاج الإسئلة وطباعتها مع الناتج
 void 	ask_and_correct_questions_answers(st_quizz &quizz){
	 for (short question_number = 0;question_number < quizz.number_of_questions;question_number++) {
		print_the_question(quizz, question_number);
		quizz.question_list[question_number].player_answer = read_question_answer();
		correct_the_question_answer(quizz,question_number);
	 }
	 quizz.is_pass = (quizz.number_of_right_answers >= quizz.number_of_wrong_answers);
 }
 //طباعة هل تجاوز الإختبار ام لا
 string get_final_results_text(bool pass) {
	 if (pass)
		 return "pass :-) ";
	 else
		 return "fail :-( ";
 }
 //        
 string get_question_level_text(en_questions_level questions_level) {
	 string arr_question_level_text[4] = { "easy","med","hard","mix" };
	 return arr_question_level_text[questions_level - 1];
 }
 void print_quizz_results(st_quizz quizz) {
	 cout << "\n---------------------------------------------\n";
	 cout << "fail results is         : " << get_final_results_text(quizz.is_pass) << endl;
	 cout << "\n---------------------------------------------\n";
	 cout << "number of questions     : " << quizz.number_of_questions<<endl;
	 cout << "questions level         : " << get_question_level_text(quizz.questions_level)<<endl;
	 cout << "operation type          :" << get_op_type_symbol(quizz.op_type) << endl;
	 cout << "number of right answers :  " << quizz.number_of_right_answers << endl;
	 cout << "number of wrong answers :  " << quizz.number_of_wrong_answers << endl;
     cout << "\n------------------------------------------------\n";
 }

void play_math_game() {
	st_quizz quizz;
	quizz.number_of_questions = read_how_many_questions();
	quizz.questions_level = read_questions_level();
    quizz.op_type = read_op_type();
	generate_quizz_questions(quizz);
	ask_and_correct_questions_answers(quizz);
	print_quizz_results(quizz);
}
void start_game() {
	char play_again = 'Y';
	do {
		reset_screen();
		play_math_game();
		cout << endl << "Do you want to play again ? To continue, press 'Y'.To stop, press 'N'" << endl;
		cin >> play_again;
	} while (play_again == 'Y'|| play_again == 'y');
}
int main() {
	srand((unsigned)time(0));
	start_game();
	return 0;
}