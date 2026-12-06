#include <iostream>
#include <string>
#include <vector> //flexible arrays

using namespace std;

class course {
    public:
    //declaring course variables
        string courseCode;
        int creditUnits;
        int score;

        // function that derives the point from score
        int getGradePoint(){
            if (score>=70) return 5;
            else if (score>=60) return 4;
            else if (score>=50) return 3;
            else if (score>=45) return 2;
            else if (score>=40) return 1;
            else return 0;
        }
};

class GPACalculator{
    private:
    //create a list that stores course objects
    vector<course> semesterCourses; // the list name is semesterCourses, it links the class course into the GPACalculator
    
    int totalPastPoints =0;
    int totalPastUnits =0;

    public:
    void addCourse(string code, int units, int score){
        course newCourse; //create the course objects 
        newCourse.courseCode= code;
        newCourse.creditUnits= units;
        newCourse.score= score;
        semesterCourses.push_back(newCourse);//adds the course object into that list
        cout<<"Course added successfully! \n";
    }

    double calculateGPA(){
        int totalPoints =0;
        int totalUnits =0;
        for (int i = 0; i < semesterCourses.size(); i++){
            totalPoints += (semesterCourses[i].creditUnits*semesterCourses[i].getGradePoint());
            totalUnits += semesterCourses[i].creditUnits;
        }
        if (totalUnits == 0)return 0.0;
        return (double)totalPoints / totalUnits; //maintain the decimal ans during the division
    }

    void saveSemester(){
        if(semesterCourses.empty()){
            cout << "Current Semester Is Empty...!\n";
            return;
        }
        //accumulate current semester data into past history totals
        for (int i = 0; i < semesterCourses.size(); i++){
            totalPastPoints += (semesterCourses[i].creditUnits*semesterCourses[i].getGradePoint());
            totalPastUnits += semesterCourses[i].creditUnits;
        }
        //wipe current list clean for the next semester
        semesterCourses.clear();
        cout << "Semester saved to history !";
    }

    double calculateCGPA(){
        int currentPoints = 0;
        int currentUnits = 0;
        for (int i = 0; i < semesterCourses.size(); i++){
            currentPoints += (semesterCourses[i].creditUnits*semesterCourses[i].getGradePoint());
            currentUnits += semesterCourses[i].creditUnits;
        }
        // combine current data with history data
        int grandTotalPoint = totalPastPoints + currentPoints;
        int grandTotalUnit = totalPastUnits + currentUnits;
        if(grandTotalUnit==0)return 0.0;
        return (double)grandTotalPoint/grandTotalUnit;
    }

    void clearSemester(){
        semesterCourses.clear();
        int totalPastPoints =0;
        int totalPastUnits =0;
        cout<<"Semester Data Cleared! \n";
    }
};

int main(){
    GPACalculator GPA;
    //declaring course variables
        string courseCode;
        int creditUnits;
        int score;
        int choice;

    do{
    cout<<"------------CGPA MENU------------------"<< endl;
    cout<<"1. Add courses for current semester " << endl;
    cout<<"2. Calculate and View Semester GPA " << endl;
    cout<<"3. Save Current semester and start new one " << endl;
    cout<<"4. Calculate Cumulative CGPA" << endl;
    cout<<"5. Clear Data" << endl;
    cout<<"6. Exit" << endl;
    cout<<"Enter a number from 1-6: ";
    cin>>choice;

    if (choice==1)
    {
        cin.ignore(); //clears any leftover 'enter' key
    cout<<"------------Add Courses------------------"<< endl;
    cout<<"input course code: ";
    getline(cin, courseCode); //reads the line even if there's space in btw
    cout<<"input course unit: ";
    cin >> creditUnits;
    cout<<"input score: ";
    cin >> score;

    GPA.addCourse(courseCode, creditUnits, score);
    
    }else if(choice==2){
        double currentGPA = GPA.calculateGPA();
        cout<<"\n========================================="<<endl;
        cout<<"Your Current Semester GPA is: "<< currentGPA;
        cout<<"\n========================================="<<endl;
        
    }else if(choice==3){
        GPA.saveSemester();

    }else if(choice==4){
        double CGPA = GPA.calculateCGPA();
        cout<<"\n========================================="<< endl;
        cout<<"Your Cumulative CGPA is: "<< CGPA ;
        cout<<"\n========================================="<< endl;

    }else if(choice==5){
        GPA.clearSemester();

    }else if(choice==6){
        cout<<"Exiting System";

    }else{
        cout<<"Invalid choice !";
    }




    // RETURN SYSTEM - 
    if (choice!=6)//choice is not equal to 5, reset and go back to the menu
    {
    cout << "\n Press enter to return to the main menu...";
    cin.clear(); //resets error flags
    cin.ignore(10000, '\n');// clears the bad inputs from the buffer
    cin.get(); // waits for a new enter
    }

    }while (choice!=6);
    
    
    return 0;
    
}