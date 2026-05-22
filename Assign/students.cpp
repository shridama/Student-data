#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

using namespace std;


struct Student {

    int hallTicketNo;
    int maths;
    int physics;
    int chemistry;
    int total;
    int rank;
};


bool compare(Student a, Student b) {

    return a.total > b.total;
}

int main() {

    
    ifstream inputFile("Data.csv");

   
    if (!inputFile) {

        cout << "File not found!" << endl;
        return 1;
    }

    vector<Student> students;

    string line;

    
    getline(inputFile, line);

    
    while (getline(inputFile, line)) {

        stringstream ss(line);

        string hallTicketNo;
        string maths;
        string physics;
        string chemistry;

       
        getline(ss, hallTicketNo, ',');
        getline(ss, maths, ',');
        getline(ss, physics, ',');
        getline(ss, chemistry, ',');

       
        Student s;
        s.hallTicketNo = stoi(hallTicketNo);
        s.maths = stoi(maths);
        s.physics = stoi(physics);
        s.chemistry = stoi(chemistry);

        s.total = s.maths + s.physics + s.chemistry;

        students.push_back(s);
    }

    
    inputFile.close();

    
    sort(students.begin(), students.end(), compare);

    
    for (int i = 0; i < students.size(); i++) {

        students[i].rank = i + 1;
    }

    
    ofstream outputFile("Data.csv");

    
    outputFile << "HallTicketNo,Maths,Physics,Chemistry,Total,Rank\n";

    
    for (int i = 0; i < students.size(); i++) {

        outputFile << students[i].hallTicketNo << ","
                   << students[i].maths << ","
                   << students[i].physics << ","
                   << students[i].chemistry << ","
                   << students[i].total << ","
                   << students[i].rank << "\n";
    }

    outputFile.close();

    cout << "File updated successfully!" << endl;

    return 0;
}