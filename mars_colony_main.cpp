// =====================================================================
// MARS COLONY MANAGER - team code file
// 35 parts, 5 members. Parts go in a loop:
// Part 1 = Faiq, Part 2 = Areeb, Part 3 = Eshaal, Part 4 = Abu Bakar,
// Part 5 = Wareesha, then Part 6 = Faiq again, and so on until Part 35.
// Each member writes only their own parts (see the PDF guide, Section 1).
// Write your part as a function (the first row of your part shows the
// function header) directly under your comment, in part order.
// =====================================================================

// PART 0 (shared top of the file: #include lines, constants, global variables, prototypes):
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// PART 0.2 - CONSTANTS
const int TOTAL_DAYS = 30;
const int TOTAL_WORKERS = 20;
const int START_VALUE = 80;
const int MAX_VALUE = 100;
const int OXYGEN_USE = 4;
const int WATER_USE = 4;
const int POWER_USE = 3;
const int FOOD_USE = 4;
const int BAR_WIDTH = 10;
const int CADET_DAY = 15;
const int POWER_LOW_LIMIT = 30;
const int WATER_LOW_LIMIT = 20;
const int EVENT_CHANCE = 30;
const int STORM_DAMAGE = 25;
const int OTHER_DAMAGE = 20;
const int SUPPLY_BONUS = 15;
const int REPAIR_PERCENT = 10;
const int REPAIR_MAX = 50;
const int RANK_SCORE = 350;
const int RULE_SLOTS = 3;

// PART 0.3 - JOB AND RESOURCE CODES
const int OXYGEN = 1;
const int WATER = 2;
const int POWER = 3;
const int FOOD = 4;
const int REPAIR = 5;

// PART 0.4 - GLOBAL VARIABLES AND ARRAYS
int resource[5];
int workers[6];
int plan[6];

string names[6] = {"", "Oxygen", "Water", "Power", "Food", "Repair"};

string playerName;

int day, daysSurvived;
int eventsSurvived, rulesApplied;
int lostDay, lostResource;
int seed;
int eventType, eventBase, eventAmount;
int powerShortage, waterShortage;

int fired[RULE_SLOTS + 1];
int ruleUsed[RULE_SLOTS + 1];
int ruleRes[RULE_SLOTS + 1];
int ruleThr[RULE_SLOTS + 1];
int ruleFrom[RULE_SLOTS + 1];
int ruleTo[RULE_SLOTS + 1];
int ruleN[RULE_SLOTS + 1];

int showTable;

// PART 0.5 - FUNCTION PROTOTYPES
int getValidInt(int low, int high);
void showMainMenu();
void getWorkers();
int askYesNo();
int askPlayAgain();
void applyRules();
void getRule(int slot);
int clamp(int value);
void printName(int code);
void printStatusLabel(int value);
void printBar(int value, int width = BAR_WIDTH);
void printEventText();
void showStatus();
void printReportHeader();
void printDayRow();
void printRule(int no);
int checkEnd();
void resetGame();
void showFinalReport(int result);
void setSeed(int reuse);
void generateEvent();
void applyEvent();
void updateResources();
void simulateSol(int autoMode);
void manualMode();
void autoRunMode();
int getResource(int code);
int getJobWorkers(int job);
void addJobWorkers(int job, int amount);
int moveWorkers(int fromJob, int toJob, int amount);
int applyOneRule(int slot);
void howToPlay();
int calcScore(int days, int avg, int events);
int getRank(int result, int score, int lostSol);

// ---------------- PART 1: getValidInt ----------------

int getValidInt(int low, int high){
    int number ;
    cin >> number ;
    while (number < low || number > high){
        cout << "Invalid input. Please enter a number between " << low << " and " << high << ":" ;
        cin >> number ;
    }
    return number ;

}

// ---------------- PART 2: showMainMenu ----------------

void showMainMenu ()
{
    cout << "==============================" << endl;
    cout << "MARS COLONY MANAGEMENT SYSTEM " << endl;
    cout << "1. Manual Mode " << endl;
    cout << "2. Automatic Mode " << endl;
    cout << "3. How to play" << endl;
    cout << "0. Exit " << endl;
    cout << "==============================" << endl;
    cout << "Enter your choice:";

}

// ---------------- PART 3: getWorkers ----------------
void getWorkers()
{
    int total;

    do
    {
        total = 0;

        for (int job = OXYGEN; job <= REPAIR; job++)
        {
            cout << names[job] << " workers: ";
            workers[job] = getValidInt(0, TOTAL_WORKERS);
            total = total + workers[job];
        }

        if (total != TOTAL_WORKERS)
        {
            cout << "Total is " << total
                 << ". It must be exactly 20. Enter all jobs again." << endl;
        }

    } while (total != TOTAL_WORKERS);
}

// ---------------- PART 4: askYesNo ----------------
int askYesNo(){
    char answer ;
    do {
        cin >> answer ;
        if (answer !='y' && answer != 'Y' && answer != 'n' && answer != 'N'){
            cout << "Please enter y or n:" ;
        }

    }
     while (answer !='y' && answer != 'Y' && answer != 'n' && answer != 'N') ;
     if (answer == 'y' || answer == 'Y'){
        return 1 ;   
     }
     return 0 ;
    }

// ---------------- PART 5: askPlayAgain ----------------

int askPlayAgain()
{
    char answer;

    cout << "Play again? y = new game, s = same seed, n = main menu: ";

    do
    {
        cin >> answer;

        if (answer != 'y' && answer != 'Y' &&
            answer != 's' && answer != 'S' &&
            answer != 'n' && answer != 'N')
        {
            cout << "Please type y, s or n: ";
        }

    } while (answer != 'y' && answer != 'Y' &&
             answer != 's' && answer != 'S' &&
             answer != 'n' && answer != 'N');

    if (answer == 'y' || answer == 'Y')
    {
        return 1;
    }

    if (answer == 's' || answer == 'S')
    {
        return 2;
    }

    return 0;
}

// ---------------- PART 6: applyRules ----------------
void applyRules()
{
 for (int i = 1; i <= RULE_SLOTS; i++){
    fired[i] = applyOneRule(i);
 }
}
// ---------------- PART 7: getRule ----------------
void getRule(int slot)
{
    cout << "Resources to watch: (1 Oxygen, 2 Water, 3 Power, 4 Food)";
    ruleRes[slot] = getValidInt(1, 4);
    cout << "Trigger when resource is below (1-99): ";
    ruleThr[slot] = getValidInt(1, 99);
    cout << "Workers to get FROM job (1 Oxygen, 2 Water, 3 Power, 4 Food, 5 Repair): ";
    ruleFROM[slot] = getValidInt(1, 5);
    do 
    {
        cout << "Workers to send TO job (1-5, should be different from FROM job): ";
        ruleTO[slot] = getValidInt(1, 5);
        if (ruleTO[slot] == ruleFROM[slot])
        {
            cout << "I SAID FROM AND TO JOBS SHOULD BE DIFFERENT BRO!";

        }
    }
    while (ruleTO[slot] == ruleFROM[slot]);
    cout << "How many workers to move: ";
    ruleN[slot] = getValidInt(1, TOTAL_WORKERS);
    ruleUsed[slot] = 1;
} 

// ---------------- PART 8: clamp ----------------
int clamp(int value)
{
    if (value > MAX_VALUE)
    {
        value = MAX_VALUE;
    }

    if (value < 0)
    {
        value = 0;
    }

    return value;
}

// ---------------- PART 9: printName ----------------
void printName(int code) {
    if (code >= OXYGEN && code <= REPAIR) {
        cout << names[code];
    }
}

// ---------------- PART 10: printStatusLabel ----------------

void printStatusLabel(int value)
{
    if (value < 20)
    {
        cout << "CRITICAL";
    }
    else if (value < 50)
    {
        cout << "LOW";
    }
    else
    {
        cout << "OK";
    }
}

// ---------------- PART 11: printBar ----------------
void printBar(int value,int width){
    int filled = (value * width +50 )/100 ;
    cout << "[" ;
    for (int i=0; i<filled; i++){
        cout << "#" ;
    }
    for (int i=filled +1; i<width; i++){
        cout << "-" ;
    }
    cout << "]" ;

}

// ---------------- PART 12: printEventText ----------------
void printEventText()
{
    switch (eventType)
    {
        case 1:
          cout << "Dust Storm! Power -";
          break;
        case 2:
          cout << "Equipment Failure! Oxygen -";
          break;
        case 3:
        cout << "Water leak! Water -";
          break;
        case 4:
        cout << "Crop Disease! Food -";
          break;
        case 5:
        cout << "Supply ship arrives! Water + 15, Food + 15";
        break;
    }
    if (eventType >= 1 && eventType <= 4)
    {
        cout << eventBase;
    }
    if (eventType >= 1 && eventType <= 4 && eventAmount < eventBase)
    {
        cout << "(Repair Crew reduced it to - " << eventAmount << ")";
    }
}

// ---------------- PART 13: showStatus ----------------
void showStatus()
{
    cout << endl << "SOL " << day << " / " << TOTAL_DAYS << endl;

    for (int i = OXYGEN; i <= FOOD; i++)
    {
        printName(i);
        cout << " ";
        printBar(resource[i]);
        cout << " " << setw(3) << resource[i] << "% ";
        printStatusLabel(resource[i]);
        cout << endl;
    }

    cout << "------------------------------" << endl;

    cout << "Workers: ";

    for (int j = OXYGEN; j <= REPAIR; j++)
    {
        cout << workers[j] << " | ";
    }

    cout << endl;

    if (eventType != 0)
    {
        cout << "EVENT: ";
        printEventText();
        cout << endl;
    }
    else
    {
        cout << "No event today" << endl;
    }

    if (powerShortage == 1)
    {
        cout << "Low power: Oxygen and Water production was halved." << endl;
    }

    if (waterShortage == 1)
    {
        cout << "Low water: Food production was halved." << endl;
    }

    cout << "------------------------------" << endl;
}

// ---------------- PART 14: printReportHeader ----------------
void printReportHeader() {
    cout << "\n";
    cout << "AUTO-RUN REPORT\n";

    cout << setw(4) << "Day"
         << setw(8) << "Oxygen"
         << setw(8) << "Water"
         << setw(8) << "Power"
         << setw(8) << "Food"
         << "  Event / rule applied\n";

    cout << "------------------------------------------------------------\n";
}

// ---------------- PART 15: printDayRow ----------------
void printDayRow()
{
    cout << setw(4) << day;

    for (int i = OXYGEN; i <= FOOD; i++)
    {
        cout << setw(8) << resource[i];
    }

    cout << "  ";

    int printed = 0;

    if (eventType != 0)
    {
        printEventText();
        cout << " ";
        printed = 1;
    }

    for (int i = 1; i <= RULE_SLOTS; i++)
    {
        if (fired[i] == 1)
        {
            cout << "[Rule " << i << "] ";
            printed = 1;
        }
    }

    if (powerShortage == 1)
    {
        cout << "Low power: production halved ";
        printed = 1;
    }

    if (waterShortage == 1)
    {
        cout << "Low water: food production halved ";
        printed = 1;
    }

    if (printed == 0)
    {
        cout << "-";
    }

    cout << endl;
}

// ---------------- PART 16: printRule ----------------
void printRule(int no){
    if (ruleUsed[no] == 0){
        cout << "Rule " << no << ": (none)" << endl ;
    }
    else{
        cout << "Rule " << no << ": If " ;
        printName(ruleRes[no]) ;
        cout << " < " << ruleThr[no] << " Then move " << ruleN[no] << " workers from " ;
        printName(ruleFrom[no]) ;
        cout << " to " ;
        printName(ruleTo[no]);
        cout << endl ;
    }
}

// ---------------- PART 17: checkEnd ----------------
int checkEnd()
{
    for (int i = OXYGEN; i <= FOOD; i++)
    {
        if (resource[i] == 0)
        {
            lostDay = day;
            lostResource = i;
            daysSurvived = day - 1;
            return 2;
        }
    }
    daysSurvived = day;
    return 0;
}

// ---------------- PART 18: resetGame ----------------
void resetGame()
{
    for (int i = OXYGEN; i <= FOOD; i++)
    {
        resource[i] = START_VALUE;
    }

    day = 0;
    daysSurvived = 0;
    eventsSurvived = 0;
    rulesApplied = 0;
    lostDay = 0;
    lostResource = 0;
    eventType = 0;
    eventBase = 0;
    eventAmount = 0;
    powerShortage = 0;
    waterShortage = 0;

    for (int i = 1; i <= RULE_SLOTS; i++)
    {
        fired[i] = 0;
    }
}
// ---------------- PART 19: showFinalReport ----------------
void showFinalReport(int result) {
    int weakest, weakestValue, avg, score, rank;
    int order[5] = {0, OXYGEN, WATER, POWER, FOOD};

    cout << "\n========== FINAL RESULT ==========\n";
    cout << "Commander : " << playerName << "\n";

    if (result == 1) {
        cout << "Result : COLONY SURVIVED 30 SOLS\n";
    }
    else {
        cout << "Result : COLONY LOST ON SOL " << lostDay << " (";
        printName(lostResource);
        cout << " = 0)\n";
    }

    cout << "Events survived: " << eventsSurvived
         << "   Rules applied: " << rulesApplied << "\n";

    for (int i = 1; i < 4; i++) {
        for (int j = 1; j <= 4 - i; j++) {
            if (resource[order[j]] > resource[order[j + 1]]) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    weakest = order[1];
    weakestValue = resource[weakest];

    cout << "Weakest resource: ";
    printName(weakest);
    cout << " " << weakestValue << "% (Sol ";

    if (result == 1) {
        cout << TOTAL_DAYS;
    }
    else {
        cout << lostDay;
    }

    cout << ")\n";

    cout << "Resources weakest to strongest: ";

    for (int i = 1; i <= 4; i++) {
        printName(order[i]);
        cout << " " << resource[order[i]] << "% ";
    }

    cout << "\n";

    avg = (resource[OXYGEN] + resource[WATER] +
           resource[POWER] + resource[FOOD]) / 4;

    score = calcScore(daysSurvived, avg, eventsSurvived);

    cout << "Score : " << score << "\n";

    rank = getRank(result, score, lostDay);

    cout << "Rank : ";

    switch (rank) {
        case 1:
            cout << "COMMANDER";
            break;

        case 2:
            cout << "SURVIVOR";
            break;

        case 3:
            cout << "CADET";
            break;

        case 4:
            cout << "FAILED MISSION";
            break;
    }

    cout << "\n";
    if (result == 1) {
        printName(weakest);
        cout << " was your weakest resource.\n";
    }
    else {
        cout << "Put more workers on ";
        printName(lostResource);
        cout << "\n";
    }
    cout << "Seed: " << seed
         << " (choose s on Play again to replay the same events)\n";

    cout << "==================================\n";
}

// ---------------- PART 20: setSeed ----------------
void setSeed(int reuse)
{
    if (reuse == 0)
    {
        seed = (int)time(0);
    }

    srand(seed);
}git

// ---------------- PART 21: generateEvent ----------------
void generateEvent(){
    eventType =0;
    eventBase =0;
    eventAmount =0;
    int roll=rand()%100;
     if(roll < EVENT_CHANCE) {
        eventType=rand()%5+1;

     }

}

// ---------------- PART 22: applyEvent ----------------
void (applyEvent)
{
    if (eventType == 0)
    {
        return;
    }
    int reduction = workers[REPAIR] * REPAIR_PERCENT;
    if (reduction > REPAIR_MAX)
    {
        reduction = REPAIR_MAX;
    }
    if (eventType == 1)
    {
        eventBase = STORM_DAMAGE;
    } 
    else if (eventType <= 4)
    {
        eventBase = OTHER_DAMAGE;
    }
    else 
    {
        eventBase = SUPPLY_BONUS;
    }
    if (eventType <= 4)
    {
        eventAmount = eventBase - (eventBase * reduction/100);
    }
    else
    {
        eventAmount = eventBase;
    }
    switch (eventType)
    {
        case 1:
        resource[POWER] = clamp(resource[POWER] - eventAmount);
        break;

        case 2:
        resource[OXYGEN] = clamp(resource[OXYGEN] - eventAmount);
        break;

        case 3:
        resource[WATER] = clamp(resource[WATER] - eventAmount);
        break;

        case 4:
        resource[FOOD] = clamp(resource[FOOD] - eventAmount);
        break;

        case 5:
        resource[WATER] = clamp(resource[WATER] + eventAmount);
        resource[FOOD] = clamp(resource[FOOD] + eventAmount);
        break;
    }
    if (eventType >= 1 && eventType <= 4)
    {
        eventsSurvived++;
    }
}

// ---------------- PART 23: updateResources ----------------
// Part 23
void updateResources()
{
    int oGain, wGain, fGain;
    powerShortage = 0;
    waterShortage = 0;

    if (resource[POWER] < POWER_LOW_LIMIT)
        powerShortage = 1;

    if (resource[WATER] < WATER_LOW_LIMIT)
        waterShortage = 1;
    oGain = workers[OXYGEN];
    wGain = workers[WATER];
    fGain = workers[FOOD];

    if (powerShortage == 1)
    {
        oGain = oGain / 2;
        wGain = wGain / 2;
    }
    if (waterShortage == 1)
        fGain = fGain / 2;
    resource[OXYGEN] = clamp(resource[OXYGEN] + oGain - OXYGEN_USE);
    resource[WATER] = clamp(resource[WATER] + wGain - WATER_USE);
    resource[POWER] = clamp(resource[POWER] + workers[POWER] - POWER_USE);
    resource[FOOD] = clamp(resource[FOOD] + fGain - FOOD_USE);
}

// ---------------- PART 24: simulateSol ----------------

void simulateSol(int autoMode) {
    for (int i = 1; i <= RULE_SLOTS; i++) {
        fired[i] = 0;
    }

    if (autoMode == 1) {
        applyRules();
    }

    generateEvent();
    applyEvent();
    updateResources();
}

// ---------------- PART 25: manualMode ----------------
void manualMode()
{
    int again, reuse, result;

    reuse = 0;

    do
    {
        resetGame();
        setSeed(reuse);

        cout << "\n========== MANUAL MODE ==========" << endl;

        day = 1;

        while (day <= TOTAL_DAYS)
        {
            cout << "\nAssign workers for Sol " << day
                 << " (total must be 20)" << endl;

            getWorkers();
            simulateSol(0);
            showStatus();

            result = checkEnd();

            if (result != 0)
            {
                break;
            }

            day++;
        }

        if (day > TOTAL_DAYS)
        {
            result = 1;
            daysSurvived = TOTAL_DAYS;
        }

        showFinalReport(result);

        again = askPlayAgain();

        if (again == 2)
        {
            reuse = 1;
        }
        else
        {
            reuse = 0;
        }

    } while (again != 0);
}

// ---------------- PART 26: autoRunMode ----------------
void autoRunMode(){
    int ruleCount, confirm,again,reuse,result;
    cout << "========== AUTO-RUN MODE ==========" <<endl;
    cout << "Enter teh starting workers (total20)" << endl;
    getWorkers();

    for (int i= OXYGEN; i<=REPAIR; i++){
        plan[i]=workers[i];
    
    }
    cout << "How many balance rules (0to3)?" ;
    ruleCount=getValidInt(0, RULE_SLOTS);
    for (int i=1; i<=RULE_SLOTS; i++){
        ruleUsed[i]=0;
    }
     for (int i=1; i<=ruleCount; i++){
        cout <<"Rule " << i << " of " << ruleCount << endl;
    getRule(i);
    }

    cout << "Show day by day table? 1=yes, 0=summary only:";
    showTable = getValidInt(0,1);
    cout << "Starting workers: ";

    for (int i= OXYGEN; i<= REPAIR; i++ ){
        cout << plan[i] << " | " ;
    }
    cout << endl;
    for (int i =1; i<= RULE_SLOTS; i++){
        printRule(i);
    }

    cout << "Run simulation? (y/n): ";
    confirm = askYesNo();

    if(confirm ==0){
        return ;
    }
    reuse = 0;

    do{
        for (int i= OXYGEN; i<=REPAIR; i++){
            workers[i]= plan[i];
        }

        resetGame();
        setSeed(reuse);
        if (showTable == 1){
            printReportHeader();
        }
        day =1;
        while (day <= TOTAL_DAYS){
            simulateSol(1);

            if(showTable ==1){
                printDayRow();
            }
            result = checkEnd();

            if (result !=0){
                break;
            }
            day++;
        }
        if (day> TOTAL_DAYS){
            result=1;
            daysSurvived = TOTAL_DAYS ;

        }
        showFinalReport(result);

        again = askPlayAgain();
        if (again ==2){
            reuse =1;
        }
        else{
            reuse=0;
        }

    }while (again!=0);

}
// ---------------- PART 27: getResource ----------------
int getResource(int code)
{
    if (code < OXYGEN || code > FOOD)
    {
        return 0;
    }
    return resource[code];
}

// ---------------- PART 28: getJobWorkers ----------------
int getJobWorkers(int job)
{
    if (job < OXYGEN || job > REPAIR)
    {
      return 0;
    }
     return workers[job];
}

// ---------------- PART 29: addJobWorkers ----------------
void addJobWorkers(int job, int amount) {
    if (job >= OXYGEN && job <= REPAIR) {
        workers[job] = workers[job] + amount;
    }
}

// ---------------- PART 30: moveWorkers ----------------
int moveWorkers(int fromJob, int toJob, int amount)
{
    if (fromJob < OXYGEN || fromJob > REPAIR ||
        toJob < OXYGEN || toJob > REPAIR ||
        fromJob == toJob || amount <= 0)
    {
        return 0;
    }

    if (getJobWorkers(fromJob) >= amount)
    {
        addJobWorkers(fromJob, -amount);
        addJobWorkers(toJob, amount);
        return 1;
    }

    return 0;
}

// ---------------- PART 31: applyOneRule ----------------
 int applyOneRule(int slot){
     if (ruleUsed[slot] == 1){
         if (getResource(ruleRes[slot]) < ruleThr[slot]){
            if (moveWorkers(ruleFrom[slot], ruleTo[slot], ruleN[slot]) == 1) {
                rulesApplied++;
                return 1;
            }
         }
     }
    return 0;
 }

// ---------------- PART 32: howToPlay ----------------
// Part 32 - howToPlay (Areeb)
void howToPlay()
{
    cout << "\n========== HOW TO PLAY ==========" << endl;
    cout << "Goal: Keep the colony alive for 30 sols. If any resource reaches 0, the colony is lost." << endl;
    cout << "Resources: Oxygen, Water, Power and Food." << endl;
    cout << "Every resource starts at 80 and stays between 0 and 100." << endl;
    cout << "There are 20 workers in five jobs. The total must always be 20." << endl;
    cout << "Each production worker adds 1 resource per sol." << endl;
    cout << "Daily use: 4 Oxygen, 4 Water, 3 Power and 4 Food." << endl;
    cout << "Power below 30 halves Oxygen and Water production." << endl;
    cout << "Water below 20 halves Food production." << endl;
    cout << "Events: Dust storm, equipment failure, water leak, crop disease and supply ship." << endl;
    cout << "Each Repair worker reduces harmful event damage by 10% (up to 50%)." << endl;
    cout << "Manual mode: Assign workers every sol. Auto-run mode: Assign workers once." << endl;
    cout << "Balance rules move workers automatically when a resource falls below a chosen level." << endl;
    cout << "Score = (days survived x 10) + average resources + (events survived x 5)." << endl;
    cout << "Ranks: Commander, Survivor, Cadet and Failed Mission." << endl;
    cout << "Press Enter to return to the menu." << endl;
    cin.ignore(1000, '\n');
    cin.get();
}

// ---------------- PART 33: calcScore ------------
int calcScore(int days, int avg, int events)
{
  return days * 10 + avg + events * 5;
}
// ---------------- PART 34: getRank ----------------
int getRank(int result, int score, int lostSol) {
    if (result == 1) {
        if (score >= RANK_SCORE) {
            return 1;
        }
        else {
            return 2;
        }
    }
    else {
        if (lostSol >= CADET_DAY) {
            return 3;
        }
        else {
            return 4;
        }
    }
}

// ---------------- PART 35: main (menu loop) ----------------
int main()
{
    int choice;

    cout << "Enter your name, Commander: ";
    getline(cin, playerName);

    if (playerName == "")
    {
        playerName = "Unknown";
    }

    cout << "Welcome, " << playerName << "!" << endl;

    do
    {
        showMainMenu();

        choice = getValidInt(0, 3);

        switch (choice)
        {
            case 1:
                manualMode();
                break;

            case 2:
                autoRunMode();
                break;

            case 3:
                howToPlay();
                break;

            case 0:
                cout << "Goodbye, " << playerName
                     << ". Mission control out." << endl;
                break;
        }

    } while (choice != 0);

    return 0;
}