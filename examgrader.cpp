#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int TOTAL_QUESTIONS = 20;

/*functions*/
void getAnswers(const string&, char[]);
int gradeExam(const char[], const char[], int[], char[][2]);
void writeReport(const int[], const char[][2], int);


int main()
{
    char correct[TOTAL_QUESTIONS];
    char student[TOTAL_QUESTIONS];

    int missedQuestions[TOTAL_QUESTIONS];
    char missedAnswers[TOTAL_QUESTIONS][2];

    getAnswers("CorrectAnswers.txt", correct);
    getAnswers("StudentAnswers.txt", student);

    int numMissed = gradeExam(correct, student,
        missedQuestions, missedAnswers);

    writeReport(missedQuestions, missedAnswers, numMissed);

    return 0;
}

/*get answers*/
void getAnswers(const string& filename, char answers[])
{
    ifstream file(filename);

    if (!file)
    {
        cout << "Error opening file: " << filename << endl;
        exit(1);
    }

    for (int i = 0; i < TOTAL_QUESTIONS; i++)
        file >> answers[i];

    file.close();
}

/*grade exam*/
int gradeExam(const char correct[], const char student[],
    int missedQuestions[], char missedAnswers[][2])
{
    int missedCount = 0;

    for (int i = 0; i < TOTAL_QUESTIONS; i++)
    {
        if (correct[i] != student[i])
        {
            missedQuestions[missedCount] = i + 1;
            missedAnswers[missedCount][0] = correct[i];
            missedAnswers[missedCount][1] = student[i];
            missedCount++;
        }
    }

    return missedCount;
}

/*write report*/
void writeReport(const int missedQuestions[],
    const char missedAnswers[][2],
    int numMissed)
{
    int correct = TOTAL_QUESTIONS - numMissed;
    double percentage =
        static_cast<double>(correct) / TOTAL_QUESTIONS * 100;

    cout << fixed << setprecision(2);

    cout << "\nExam Report\n";
    cout << "---------------------------------\n";

    if (numMissed > 0)
    {
        cout << "Questions Missed\n";
        cout << "Q#   Correct   Student\n";

        for (int i = 0; i < numMissed; i++)
        {
            cout << setw(2) << missedQuestions[i] << "      "
                << missedAnswers[i][0] << "         "
                << missedAnswers[i][1] << endl;
        }
    }
    else
        cout << "No questions missed.\n";

    cout << "\nTotal Missed: " << numMissed << endl;
    cout << "Percentage: " << percentage << "%\n";

    if (percentage >= 70.0)
        cout << "You passed the exam\n";
    else
        cout << "You failed the exam\n";
}

