#include<iostream>
#include<string>
using namespace std;
void printheader(const char* title){
    cout<<"\n====================================================\n";
    cout<<"          "<<title;
    cout<<"\n====================================================\n";
}
void endingline(){
	cout<<"<----------------------------------------------------------------------------->"<<endl;
}
class Book{
    public:
        string author;
        string title;
        int id;
        double isbn;
        string status;
        string category;
        void display(){
            cout<<"ID "<<id<<"|TITLE "<<title<<"|Author "<<author<<"|Status "<<status<<endl;
        }        
};
class Student{
    public:
        string name;
        string department;
        string semester;
        int id;
        int borrowedbook[5];
        int borrowcount;
        Student(){
            borrowcount=0;
        }
};
class LibrarySystem{
    private:
        Book books[100];
        Student students[100];
        int bookCount;
        int studentCount;        
    public:
        LibrarySystem(){
            bookCount=5;
            studentCount=5;
            books[0].title="C++ programming";
            books[0].author="Bjarnae Stroustrup";
            books[0].id=101;
            books[0].status="Available";
            books[1].title="Physics";
            books[1].author="Bjarnae Stro";
            books[1].id=102;
            books[1].status="Available";
            books[2].title="Calculus";
            books[2].author="Bjar Stroustrup";
            books[2].id=103;
            books[2].status="Available";
            books[3].title="Mathematics";
            books[3].author="Bjarnae Stroustrup";
            books[3].id=104;
            books[3].status="Available";
            books[4].title="Software engineering";
            books[4].author="Bjarstrup";
            books[4].id=105;
            books[4].status="Available";            
            students[0].name="Esha Asif";
            students[0].id=1001;
            students[1].name="Nafeesa Mudassar";
            students[1].id=1002;
            students[2].name="Alisha Noman";
            students[2].id=1003;
            students[3].name="Haneefa Bilal";
            students[3].id=1004;
            students[4].name="Syeda Ayesha";
            students[4].id=1005;
        }        
        void run(){
            int choice;
            while(true){
                printheader("Library Management System");
                cout<<"\n1.Book Operations\n2.Student Operations\n3.Borrow\n4.Return \n5.Membership\n6.feedback \n7.Exit \nChoice: ";
                cin>>choice;
                cin.ignore();                
                if(choice==1){
                    bookOperations();
                    endingline();
                }
                else if(choice==2){
                    studentOperations();
                    endingline();
                }
                else if(choice==3){
                    borrowBook();
                    endingline();
                }
                else if(choice==4){
                    returnBook();
                    endingline();
                }
                else if(choice==5){
                    membership();
                    endingline();
                }
                else if(choice==6){
                	feedback();
                	endingline();
                	cout<<"Thanks for your feedback! ";
                	break;
				}
                else if(choice==7){
                    cout<<"THANK YOU FOR USING OUR LIBRARY SYSTEM!\n";
                    endingline();
                    break;
                }
                else{
                    cout<<"invalid choice..\n";
                }
            }
        }        
        void bookOperations(){
            int choice;
            printheader("BOOK OPERATIONS");
            cout<<"1.View All Books\n2.ADD BOOK\n3.Back\nChoice: ";
            cin>>choice;            
            if(choice==1){
                printheader("View All Books");
                for(int i=0;i<bookCount;i++){
                    books[i].display();
                }
            }
            else if(choice==2){
                if(bookCount<100){
                    cout<<"Enter book title: ";
                    cin.ignore();
                    getline(cin,books[bookCount].title);
                    cout<<"Enter author name: ";
                    getline(cin,books[bookCount].author);
                    cout<<"Enter book ID: ";
                    cin>>books[bookCount].id;
                    cout<<"Enter Book's ISBN(International Standard Book Number): ";
                    cin>>books[bookCount].isbn;
                    cin.ignore();
                    cout<<"Enter your book category: ";
                    getline(cin,books[bookCount].category);
                    books[bookCount].status="Available";
                    bookCount++;
                    cout<<"Book added successfully.\n";
                }
                else{
                    cout<<"Library is full! Cannot Add more books.\n";
                }
            }
        }        
        void studentOperations(){
            int choice;
            printheader("Student Operation");
            cout<<"1.ADD STUDENT\n2.View All students\n3.Back\nChoice: ";
            cin>>choice;            
            if(choice==1){
                if(studentCount<100){
                    cout<<"Enter Student Name: ";
                    cin.ignore();
                    getline(cin,students[studentCount].name);
                    cout<<"Enter department: ";
                    getline(cin,students[studentCount].department);
                    cout<<"Enter semester: ";
                    getline(cin,students[studentCount].semester);
                    cout<<"Enter student ID: ";
                    cin>>students[studentCount].id;
                    studentCount++;
                    cout<<"Student added successfully!\n";
                }
                else{
                    cout<<"Student list is full! Cannot add more students!\n";
                }
            }
            else if(choice==2){
                int idAccess;
                cout<<"Enter your library id to verify Access: ";
                cin>>idAccess;
                if(idAccess==8182){
                    printheader("All students");
                    for(int i=0;i<studentCount;i++){
                        cout<<"ID: "<<students[i].id<<"| Name: "<<students[i].name<<"| Department: "<<students[i].department<<endl;
                    }
                }
                else{
                    cout<<"Access denied! Only eligible library ids accessors can view all students data!\n";        
                }
            }
        }        
        void borrowBook(){
            int id, bookId;
            printheader("BORROW BOOK");
            cout<<"Enter book id: ";
            cin>>bookId;
            cout<<"Enter student id: ";
            cin>>id;            
            int studentIndex=-1;
            int bookIndex=-1;            
            for(int i=0;i<studentCount;i++){
                if(students[i].id==id){
                    studentIndex=i;
                    break;
                }
            }            
            for(int i=0;i<bookCount;i++){
                if(books[i].id==bookId){
                    bookIndex=i;
                    break;
                }
            }            
            if(studentIndex==-1){
                cout<<"Student not found!\n";
                endingline();
            }
            else if(bookIndex==-1){
                cout<<"Book is not found!\n";
            }
            else if(books[bookIndex].status=="Borrowed"){
                cout<<"Book is already borrowed!\n";
            }
            else if(students[studentIndex].borrowcount>=5){
                cout<<"Student has reached maximum borrowing limit!\n";
            }
            else{
                books[bookIndex].status="Borrowed";
                students[studentIndex].borrowedbook[students[studentIndex].borrowcount]=bookId;
                students[studentIndex].borrowcount++;
                cout<<"Book borrowed successfully!\n";
            }
        }        
        void returnBook(){
            int id, bookId;
            cout<<"Enter student id: ";
            cin>>id;
            cout<<"Enter book id: ";
            cin>>bookId;            
            int bookIndex=-1;
            int studentIndex=-1;            
            for(int i=0;i<bookCount;i++){
                if(books[i].id==bookId){
                    bookIndex=i;
                    break;
                }
            }            
            for(int i=0;i<studentCount;i++){
                if(students[i].id==id){
                    studentIndex=i;
                    break;
                }
            }            
            if(bookIndex==-1){
                cout<<"OOP's Book is not found!\n";
            }
            else if(studentIndex==-1){
                cout<<"OOP's Student is not found!\n";
            }
            else if(books[bookIndex].status=="Available"){
                cout<<"This book is not borrowed!\n";
            }
            else{
                int found=0;
                for(int i=0;i<students[studentIndex].borrowcount;i++){
                    if(students[studentIndex].borrowedbook[i]==bookId){
                        found=1;
                        for(int j=i;j<students[studentIndex].borrowcount-1;j++){
                            students[studentIndex].borrowedbook[j]=students[studentIndex].borrowedbook[j+1];
                        }
                        students[studentIndex].borrowcount--;
                        break;
                    }
                }                
                if(found){
                    books[bookIndex].status="Available";
                    cout<<"Book returned successfully!\n";
                }
                else{
                    cout<<"The student didn't borrow this book!\n";
                }
            }
        }        
        void membership(){
            printheader("Membership");
            cout<<"\n-----------------------------\n";
            cout<<"     Membership plans";
            cout<<"\n-----------------------------\n";
            cout<<"Plan 1:(monthly Rs.1700)\n";
            cout<<"<<Services>>\n";
            cout<<"|Access to digital library.\n|Can borrow upto 5 books at a time.\n|Extended due dates(upto 30 days!).\n|Free participation in library workshops.\n|Access to services of all weekly membership also.\n";
            cout<<"Plan 2:(Weekly Rs.850)\n";
            cout<<"<<Services>>\n";
            cout<<"|Can borrow upto 2 books at a time.\n|Access to reading lounge\n|Extended due dates upto 7 days!\n|Access to limited digital services.\n";
            cout<<"Enter your choice(enter 1 or 2): ";            
            int choice;
            cin>>choice;
            cin.ignore();            
            if(choice==1 || choice==2){
                string name, department;
                int id;
                cout<<"Enter your name: ";
                getline(cin,name);
                cout<<"Enter your department: ";
                getline(cin,department);
                cout<<"Enter your id: ";
                cin>>id;
                cin.ignore();
                cout<<"\nSelect payment method:\n";
                cout<<"1. Online Payment\n2. Cash Payment\n";
                cout<<"Enter your choice (1-2): ";
                int paymentChoice;
                cin>>paymentChoice;
                cin.ignore();                
                if(paymentChoice == 1) {
                    printheader("Online Payment");                                      
                    cout<<"Select payment app: "<<endl;
                    cout<<"1. EasyPaisa\n2. JazzCash\n3. Bank Transfer\n";
                    cout<<"Enter your choice (1-3): ";
                    int appChoice;
                    cin>>appChoice;
                    cin.ignore();                    
                    string appName;
                    switch(appChoice) {
                        case 1: appName = "EasyPaisa"; break;
                        case 2: appName = "JazzCash"; break;
                        case 3: appName = "Bank Transfer"; break;
                        default: appName = "Unknown"; break;                    }                    
                    string accountName;
                    cout<<"Enter your "<<appName<<" account name: ";
                    getline(cin, accountName);                    
                    cout<<"\nPlease send Rs."<<(choice==1?1700:850)<<" to our account:\n";
                    cout<<"Account Title: Library Management System\n";
                    cout<<"Account Number: 1234567890123\n";
                    cout<<"Bank: Digital Bank\n";                   
                    cout<<"\nPayment processing...\n";
                    cout<<"\nPayment successful! Membership activated.\n";
                }
                else {
                    cout<<"\nPlease visit library office to complete cash payment.\n";
                    cout<<"Your membership will be activated after payment.\n";
                }                
                if(studentCount<100){
                    students[studentCount].name = name;
                    students[studentCount].department = department;
                    students[studentCount].id = id;
                    studentCount++;
                    cout<<"Membership registered successfully!\n";
                }
                else{
                    cout<<"Student list is full! Cannot add more members!\n";
                }
            }
            else{
                cout<<"Invalid choice!\n";
            }
        }
        void feedback(){
        	printheader(" FEEDBACK ");
        	string fb;
        	cout<<"Give feedback to our library system. \n";
        	getline(cin,fb);
		}
};
int main(){
    LibrarySystem l;
    l.run();
    return 0;
}
