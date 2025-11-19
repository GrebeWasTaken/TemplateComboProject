#include <format>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;
// Functions to write.
// You do NOT need to write doxygen comments for these. You may add extra helper
// functions if you want. Work on them one at a time.

string formatTimeToAMPM(int hours, int minutes)
{
  if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
    throw logic_error("Invalid time");
  }

  bool isPM = (hours >= 12);
  int hour12 = hours % 12;
  if (hour12 == 0) {
    hour12 = 12;
  }

  ostringstream out;
  out << hour12 << ":" << setw(2) << setfill('0') << minutes << " "
      << (isPM ? "PM" : "AM");
  return out.str();
}

string reformatTime(const string& time24)
{
  int hours = stoi(time24.substr(0, 2));
  int minutes = stoi(time24.substr(3, 2));

  try {
    return formatTimeToAMPM(hours, minutes);
  } catch (logic_error&) {
    return "???";
  }
}

int main()
{
  string targetUser;
  cout << "enter username: ";
  cin >> targetUser;

  cout << "\n\n";

  ifstream inFile("WebLog.txt");
  if (!inFile) {
    cerr << "Error opening WebLog.txt\n";
    return 1;
  }

  cout << left << setw(20) << "Name" << setw(20) << "Time" << right << setw(10)
       << "minutes" << "\n";
  cout << "--------------------------------------------------\n";

  string ip,user,time24;
  int minutes;
  int totalMinutes = 0;

  while (inFile >> ip >> user >> time24 >> minutes){
    if (user == targetUser){
      string time12 = reformatTime(time24);
      cout << left << setw(20) << user << setw(20) << time12 << right << setw(10) <<
      minutes << "\n";

      totalMinutes += minutes;
    }
  }

  cout << "--------------------------------------------------\n";

  cout << left << setw(40) << "Total minutes:" << right << setw(10)
      << totalMinutes << "\n";

  cout << endl;

  return 0;
}
