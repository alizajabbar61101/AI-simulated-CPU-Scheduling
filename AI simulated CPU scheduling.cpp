#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
#include<iomanip>
#include<string>
#include<ctime>
#include<cstdlib>
#include<climits>
#include<cmath>
#include<stdexcept>
#include "AI simulated CPU scheduling.h"
using namespace std;
Process::Process(int id, int arrival,
    int burst, int pri) {


    try {
        if (id <= 0)
            throw invalid_argument(
                "Process ID must be > 0");
        if (arrival < 0)
            throw invalid_argument(
                "Arrival time cannot be negative");
        if (burst <= 0)
            throw invalid_argument(
                "Burst time must be > 0");
        if (pri < 0)
            throw invalid_argument(
                "Priority cannot be negative");

        processid = id;
        arrivaltime = arrival;
        bursttime = burst;
        remainingtime = burst;
        priority = pri;
        completiontime = 0;
        waitingtime = 0;
        turnaroundtime = 0;
        predictedburst = burst;
        rewardscore = 0.0;
        firstexecutiontime = -1;
    }
    catch (const invalid_argument& e) {
        cout << "[ERROR] Process creation"
            << " failed: "
            << e.what() << "\n";

        processid = id;
        arrivaltime = max(0, arrival);
        bursttime = max(1, burst);
        remainingtime = max(1, burst);
        priority = max(0, pri);
        completiontime = 0;
        waitingtime = 0;
        turnaroundtime = 0;
        predictedburst = bursttime;
        rewardscore = 0.0;
        firstexecutiontime = -1;
    }
}

int Process::getprocessid() const {
    return processid;
}
int Process::getarrivaltime() const {
    return arrivaltime;
}
int Process::getbursttime() const {
    return bursttime;
}
int Process::getremainingtime() const {
    return remainingtime;
}
int Process::getpriority() const {
    return priority;
}
int Process::getcompletiontime() const {
    return completiontime;
}
int Process::getwaitingtime() const {
    return waitingtime;
}
int Process::getturnaroundtime() const {
    return turnaroundtime;
}
int Process::getpredictedburst() const {
    return predictedburst;
}
float Process::getrewardscore() const {
    return rewardscore;
}
int Process::getfirstexecutiontime()
const {
    return firstexecutiontime;
}
void Process::setremainingtime(int t) {
    remainingtime = t;
}
void Process::setpriority(int p) {
    priority = p;
}
void Process::setcompletiontime(int t) {
    completiontime = t;
}
void Process::setwaitingtime(int t) {
    waitingtime = t;
}
void Process::setturnaroundtime(int t) {
    turnaroundtime = t;
}
void Process::setpredictedburst(int t) {
    predictedburst = t;
}
void Process::setrewardscore(float r) {
    rewardscore = r;
}
void Process::setfirstexecutiontime(
    int t) {
    if (firstexecutiontime == -1)
        firstexecutiontime = t;
}
void Process::calculateturnaround() {
    turnaroundtime =
        completiontime - arrivaltime;
}
void Process::calculatewaiting() {
    waitingtime =
        turnaroundtime - bursttime;
}
void Process::display() const {
    cout << "-----------------------------\n";
    cout << "Process ID      : "
        << processid << "\n";
    cout << "Arrival Time    : "
        << arrivaltime << "\n";
    cout << "Burst Time      : "
        << bursttime << "\n";
    cout << "Priority        : "
        << priority << "\n";
    cout << "Predicted Burst : "
        << predictedburst << "\n";
    cout << "Reward Score    : "
        << rewardscore << "\n";
    cout << "-----------------------------\n";
}

void ReadyQueue::addprocess(
    const Process& p) {
    processes.push_back(p);
}

void ReadyQueue::removeprocess(int pid) {
    try {
        bool found = false;
        for (auto it = processes.begin();
            it != processes.end(); ++it) {
            if (it->getprocessid() == pid) {
                processes.erase(it);
                found = true;
                return;
            }
        }
        if (!found)
            throw runtime_error(
                "Process not found"
                " in ReadyQueue");
    }
    catch (const runtime_error& e) {
        cout << "[WARNING] "
            << e.what() << "\n";
    }
}

Process& ReadyQueue::getprocess(
    int index) {
    try {
        if (index < 0 ||
            index >= (int)processes.size())
            throw out_of_range(
                "Invalid process index");
        return processes[index];
    }
    catch (const out_of_range& e) {
        cout << "[ERROR] "
            << e.what() << "\n";
        throw;
    }
}

int ReadyQueue::getsize() const {
    return (int)processes.size();
}

bool ReadyQueue::isempty() const {
    return processes.empty();
}

void ReadyQueue::sortbyarrival() {
    sort(processes.begin(),
        processes.end(),
        [](Process& a, Process& b) {
            return a.getarrivaltime() <
                b.getarrivaltime();
        });
}

void ReadyQueue::sortbyburst() {
    sort(processes.begin(),
        processes.end(),
        [](Process& a, Process& b) {
            return a.getbursttime() <
                b.getbursttime();
        });
}

void ReadyQueue::sortbypriority() {
    sort(processes.begin(),
        processes.end(),
        [](Process& a, Process& b) {
            return a.getpriority() >
                b.getpriority();
        });
}

void ReadyQueue::sortbypredictedburst() {
    sort(processes.begin(),
        processes.end(),
        [](Process& a, Process& b) {
            return a.getpredictedburst() <
                b.getpredictedburst();
        });
}

void ReadyQueue::displayall() const {
    for (const auto& p : processes) {
        p.display();
    }
}


ProcessGenerator::ProcessGenerator() {

    srand((unsigned int)time(0));
}

vector<Process>
ProcessGenerator::generatemanual() {
    try {
        int n;
        cout << "Enter number of"
            << " processes: ";
        cin >> n;

        if (n <= 0)
            throw invalid_argument(
                "Number of processes"
                " must be > 0");

        processes.clear();

        for (int i = 0; i < n; i++) {
            int arrival, burst, priority;
            cout << "\nProcess "
                << i + 1 << ":\n";
            cout << "Arrival Time : ";
            cin >> arrival;
            cout << "Burst Time   : ";
            cin >> burst;
            cout << "Priority     : ";
            cin >> priority;

            if (burst <= 0)
                throw invalid_argument(
                    "Burst time must"
                    " be positive");

            Process p(i + 1, arrival,
                burst, priority);
            processes.push_back(p);
        }
        return processes;
    }
    catch (const invalid_argument& e) {
        cout << "[ERROR] Input error: "
            << e.what() << "\n";
        cout << "Using default process\n";
        processes.clear();
        processes.push_back(
            Process(1, 0, 5, 1));
        return processes;
    }
}

vector<Process>
ProcessGenerator::generaterandom(
    int count) {
    try {
        if (count <= 0)
            throw invalid_argument(
                "Count must be > 0");

        processes.clear();

        for (int i = 0; i < count; i++) {
            int arrival = rand() % 10;
            int burst = rand() % 15 + 1;
            int priority = rand() % 5 + 1;
            Process p(i + 1, arrival,
                burst, priority);
            processes.push_back(p);
        }
        return processes;
    }
    catch (const invalid_argument& e) {
        cout << "[ERROR] "
            << e.what() << "\n";
        processes.clear();
        processes.push_back(
            Process(1, 0, 5, 1));
        return processes;
    }
}
void ProcessGenerator::displayprocesses()
const {
    if (processes.empty()) {
        cout << "[WARNING] No processes"
            << " to display\n";
        return;
    }
    for (const auto& p : processes) {
        p.display();
    }
}


Scheduler::Scheduler() {
    currenttime = 0;
    busytime = 0;
}

Scheduler::~Scheduler() {}

void Scheduler::loadprocesses(
    vector<Process>& processes) {
    readyqueue = ReadyQueue();
    for (auto& p : processes) {
        readyqueue.addprocess(p);
    }
}

void Scheduler::calculatemetrics() {
    for (auto& p : completed) {
        p.calculateturnaround();
        p.calculatewaiting();
    }
}

void Scheduler::displayresults() const {
    try {
        if (completed.empty())
            throw runtime_error(
                "No completed processes"
                " to display");

        cout << "\n[ "
            << getname()
            << " RESULTS ]\n";
        cout << left
            << setw(8) << "PID"
            << setw(10) << "AT"
            << setw(10) << "BT"
            << setw(10) << "CT"
            << setw(10) << "TAT"
            << setw(10) << "WT"
            << setw(12) << "Response"
            << "\n";
        cout << "--------------------------------------------"
            << "----------\n";

        for (const auto& p : completed) {
            int response =
                p.getfirstexecutiontime()
                == -1 ? 0 :
                p.getfirstexecutiontime()
                - p.getarrivaltime();

            cout << left
                << setw(8)
                << p.getprocessid()
                << setw(10)
                << p.getarrivaltime()
                << setw(10)
                << p.getbursttime()
                << setw(10)
                << p.getcompletiontime()
                << setw(10)
                << p.getturnaroundtime()
                << setw(10)
                << p.getwaitingtime()
                << setw(12)
                << response
                << "\n";
        }

        cout << "\nAvg Waiting Time    : "
            << fixed << setprecision(2)
            << getavgwaitingtime()
            << "\n";
        cout << "Avg Turnaround Time : "
            << fixed << setprecision(2)
            << getavgturnaround()
            << "\n";
        cout << "Avg Response Time   : "
            << fixed << setprecision(2)
            << getavgresponsetime()
            << "\n";
        cout << "CPU Utilization     : "
            << fixed << setprecision(2)
            << getcpuutilization()
            << "%\n";
        cout << "Throughput          : "
            << fixed << setprecision(4)
            << getthroughput()
            << " proc/unit\n";
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] "
            << e.what() << "\n";
    }
}
float Scheduler::getavgwaitingtime()
const {
    if (completed.empty()) return 0;
    float total = 0;
    for (const auto& p : completed) {
        total += p.getwaitingtime();
    }
    return total /
        (float)completed.size();
}

float Scheduler::getavgturnaround()
const {
    if (completed.empty()) return 0;
    float total = 0;
    for (const auto& p : completed) {
        total += p.getturnaroundtime();
    }
    return total /
        (float)completed.size();
}

float Scheduler::getcpuutilization()
const {
    if (currenttime == 0) return 0;
    return ((float)busytime /
        (float)currenttime) * 100.0f;
}

float Scheduler::getthroughput() const {
    if (currenttime == 0) return 0;
    return (float)completed.size() /
        (float)currenttime;
}

float Scheduler::getavgresponsetime()
const {
    if (completed.empty()) return 0;
    float total = 0;
    int count = 0;
    for (const auto& p : completed) {
        if (p.getfirstexecutiontime()
            != -1) {
            total +=
                p.getfirstexecutiontime()
                - p.getarrivaltime();
            count++;
        }
    }
    return count > 0 ?
        total / (float)count : 0;
}


string FCFS::getname() const {
    return "FCFS";
}

void FCFS::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        loadprocesses(processes);
        readyqueue.sortbyarrival();
        int n = (int)processes.size();

        for (int i = 0; i < n; i++) {
            Process& p =
                readyqueue.getprocess(i);
            if (currenttime <
                p.getarrivaltime()) {
                currenttime =
                    p.getarrivaltime();
            }
            p.setfirstexecutiontime(
                currenttime);
            busytime += p.getbursttime();
            currenttime += p.getbursttime();
            p.setcompletiontime(currenttime);
            completed.push_back(p);
        }
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] FCFS: "
            << e.what() << "\n";
    }
}

string SJF::getname() const {
    return "SJF";
}

void SJF::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        int n = (int)processes.size();
        vector<bool> visited(n, false);
        int done = 0;

        while (done < n) {
            int shortest = -1;
            int minburst = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!visited[i] &&
                    processes[i]
                    .getarrivaltime()
                    <= currenttime &&
                    processes[i]
                    .getbursttime()
                    < minburst) {
                    minburst =
                        processes[i]
                        .getbursttime();
                    shortest = i;
                }
            }

            if (shortest == -1) {
                currenttime++;
                continue;
            }

            processes[shortest]
                .setfirstexecutiontime(
                    currenttime);
            busytime +=
                processes[shortest]
                .getbursttime();
            visited[shortest] = true;
            currenttime +=
                processes[shortest]
                .getbursttime();
            processes[shortest]
                .setcompletiontime(
                    currenttime);
            completed.push_back(
                processes[shortest]);
            done++;
        }
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] SJF: "
            << e.what() << "\n";
    }
}
RoundRobin::RoundRobin(int q) {
    quantum = q;
}

string RoundRobin::getname() const {
    return "Round Robin";
}

void RoundRobin::setquantum(int q) {
    quantum = q;
}

int RoundRobin::getquantum() const {
    return quantum;
}

void RoundRobin::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        int n = (int)processes.size();

        vector<Process> readylist =
            processes;
        for (auto& p : readylist) {
            p.setremainingtime(
                p.getbursttime());
        }

        sort(readylist.begin(),
            readylist.end(),
            [](Process& a, Process& b) {
                return a.getarrivaltime()
                    < b.getarrivaltime();
            });

        queue<int> rq;
        vector<bool> inqueue(n, false);
        int done = 0;
        int i = 1;

        rq.push(0);
        inqueue[0] = true;

        while (done < n) {
            if (rq.empty()) {
                currenttime++;
                while (i < n &&
                    readylist[i]
                    .getarrivaltime()
                    <= currenttime) {
                    if (!inqueue[i]) {
                        rq.push(i);
                        inqueue[i] = true;
                    }
                    i++;
                }
                continue;
            }

            int idx = rq.front();
            rq.pop();

            if (readylist[idx]
                .getfirstexecutiontime()
                == -1) {
                readylist[idx]
                    .setfirstexecutiontime(
                        currenttime);
            }

            int exec = min(quantum,
                readylist[idx]
                .getremainingtime());

            busytime += exec;
            currenttime += exec;
            readylist[idx]
                .setremainingtime(
                    readylist[idx]
                    .getremainingtime()
                    - exec);

            while (i < n &&
                readylist[i]
                .getarrivaltime()
                <= currenttime) {
                if (!inqueue[i]) {
                    rq.push(i);
                    inqueue[i] = true;
                }
                i++;
            }

            if (readylist[idx]
                .getremainingtime() == 0) {
                readylist[idx]
                    .setcompletiontime(
                        currenttime);
                completed.push_back(
                    readylist[idx]);
                done++;
            }
            else {
                rq.push(idx);
            }
        }
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] RoundRobin: "
            << e.what() << "\n";
    }
}
string PriorityScheduler::getname()
const {
    return "Priority Scheduler";
}

void PriorityScheduler::applyaging(
    vector<Process>& processes,
    int currenttime) {
    for (auto& p : processes) {
        if (currenttime -
            p.getarrivaltime() > 10) {
            p.setpriority(
                p.getpriority() + 1);
        }
    }
}

void PriorityScheduler::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        int n = (int)processes.size();
        vector<bool> visited(n, false);
        int done = 0;

        while (done < n) {
            applyaging(processes,
                currenttime);
            int highest = -1;
            int maxpriority = -1;

            for (int i = 0; i < n; i++) {
                if (!visited[i] &&
                    processes[i]
                    .getarrivaltime()
                    <= currenttime &&
                    processes[i]
                    .getpriority()
            > maxpriority) {
                    maxpriority =
                        processes[i]
                        .getpriority();
                    highest = i;
                }
            }

            if (highest == -1) {
                currenttime++;
                continue;
            }

            processes[highest]
                .setfirstexecutiontime(
                    currenttime);
            busytime +=
                processes[highest]
                .getbursttime();
            visited[highest] = true;
            currenttime +=
                processes[highest]
                .getbursttime();
            processes[highest]
                .setcompletiontime(
                    currenttime);
            completed.push_back(
                processes[highest]);
            done++;
        }
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] Priority: "
            << e.what() << "\n";
    }
}


MLFQScheduler::MLFQScheduler(int lev) {
    levels = lev;
    queues.resize(levels);
    quantums.resize(levels);
    quantums[0] = 4;
    quantums[1] = 8;
    quantums[2] = 16;
}

string MLFQScheduler::getname() const {
    return "MLFQ Scheduler";
}

void MLFQScheduler::demoteprocess(
    int& level) {
    if (level < levels - 1) {
        level++;
    }
}

void MLFQScheduler::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        int n = (int)processes.size();

        vector<Process> readylist =
            processes;
        for (auto& p : readylist) {
            p.setremainingtime(
                p.getbursttime());
        }

        sort(readylist.begin(),
            readylist.end(),
            [](Process& a, Process& b) {
                return a.getarrivaltime()
                    < b.getarrivaltime();
            });

        for (int lv = 0;
            lv < levels; lv++) {
            while (!queues[lv].empty())
                queues[lv].pop();
        }

        vector<int> processlevel(n, 0);
        vector<bool> inqueue(n, false);
        int done = 0;
        int i = 0;

        while (i < n &&
            readylist[i].getarrivaltime()
            <= currenttime) {
            queues[0].push(i);
            inqueue[i] = true;
            i++;
        }

        while (done < n) {
            int currentlevel = -1;
            for (int lv = 0;
                lv < levels; lv++) {
                if (!queues[lv].empty()) {
                    currentlevel = lv;
                    break;
                }
            }

            if (currentlevel == -1) {
                currenttime++;
                while (i < n &&
                    readylist[i]
                    .getarrivaltime()
                    <= currenttime) {
                    if (!inqueue[i]) {
                        queues[0].push(i);
                        inqueue[i] = true;
                    }
                    i++;
                }
                continue;
            }

            int idx =
                queues[currentlevel]
                .front();
            queues[currentlevel].pop();

            if (readylist[idx]
                .getfirstexecutiontime()
                == -1) {
                readylist[idx]
                    .setfirstexecutiontime(
                        currenttime);
            }

            int q = quantums[currentlevel];
            int exec = min(q,
                readylist[idx]
                .getremainingtime());

            busytime += exec;
            currenttime += exec;
            readylist[idx]
                .setremainingtime(
                    readylist[idx]
                    .getremainingtime()
                    - exec);

            while (i < n &&
                readylist[i]
                .getarrivaltime()
                <= currenttime) {
                if (!inqueue[i]) {
                    queues[0].push(i);
                    inqueue[i] = true;
                }
                i++;
            }

            if (readylist[idx]
                .getremainingtime() == 0) {
                readylist[idx]
                    .setcompletiontime(
                        currenttime);
                completed.push_back(
                    readylist[idx]);
                done++;
            }
            else {
                demoteprocess(
                    processlevel[idx]);
                queues[processlevel[idx]]
                    .push(idx);
            }
        }
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] MLFQ: "
            << e.what() << "\n";
    }
}
BurstPredictor::BurstPredictor(
    double a, int initial) {
    try {
        if (a <= 0 || a >= 1)
            throw invalid_argument(
                "Alpha must be between"
                " 0 and 1");
        alpha = a;
        previousprediction = initial;
    }
    catch (const invalid_argument& e) {
        cout << "[WARNING] BurstPredictor:"
            << e.what()
            << " Using default 0.6\n";
        alpha = 0.6;
        previousprediction = initial;
    }
}

int BurstPredictor::predict() {
    try {
        int predicted;

        if (history.empty()) {

            predicted = previousprediction;
        }
        else {

            int last_actual =
                history.back();
            predicted = (int)(
                alpha * last_actual +
                (1 - alpha) *
                previousprediction);
        }


        predictions.push_back(predicted);

        previousprediction = predicted;

        return predicted;
    }
    catch (...) {
        cout << "[ERROR] Prediction"
            << " failed\n";
        return previousprediction;
    }
}
void BurstPredictor::updatehistory(
    int actualburst) {
    try {
        if (actualburst <= 0)
            throw invalid_argument(
                "Actual burst must be > 0");
        history.push_back(actualburst);
    }
    catch (const invalid_argument& e) {
        cout << "[WARNING] "
            << e.what() << "\n";
    }
}

float BurstPredictor::getaccuracy()
const {
    if (history.empty() ||
        predictions.empty()) return 0;

    int n = min(
        (int)history.size(),
        (int)predictions.size());
    float totalerror = 0;

    for (int i = 0; i < n; i++) {
        if (history[i] != 0) {
            float error = (float)abs(
                history[i] -
                predictions[i]);
            totalerror +=
                (error / history[i])
                * 100;
        }
    }
    float accuracy =
        100.0f - (totalerror / n);
    return max(0.0f, accuracy);
}

void BurstPredictor::reset() {
    previousprediction = 5;
    history.clear();
    predictions.clear();
}

int BurstPredictor::getlastprediction()
const {
    return previousprediction;
}

void BurstPredictor::displaypredictions()
const {
    cout << "\n[ AI BURST PREDICTION"
        << " LOG ]\n";
    cout << left
        << setw(8) << "PID"
        << setw(12) << "Actual"
        << setw(12) << "Predicted"
        << setw(12) << "Error%"
        << "\n";
    cout << "--------------------------------------------\n";

    int n = min(
        (int)history.size(),
        (int)predictions.size());

    for (int i = 0; i < n; i++) {
        float errorpct = 0;
        if (history[i] != 0) {
            float error = (float)abs(
                history[i] -
                predictions[i]);
            errorpct =
                (error / history[i])
                * 100;
        }

        cout << left
            << setw(8) << i + 1
            << setw(12) << history[i]
            << setw(12) << predictions[i]
            << setw(12) << fixed
            << setprecision(1)
            << errorpct << "%\n";
    }
    cout << "\nOverall Prediction"
        << " Accuracy: "
        << fixed << setprecision(2)
        << getaccuracy() << "%\n";
}


AIScheduler::AIScheduler(
    int q, double alpha)
    : predictor(alpha, 5) {
    quantum = q;
}

string AIScheduler::getname() const {
    return "AI Hybrid Scheduler";
}

void AIScheduler::applyaging(
    vector<Process>& processes,
    int currenttime) {
    for (auto& p : processes) {
        if (currenttime -
            p.getarrivaltime() > 8) {
            p.setpriority(
                p.getpriority() + 1);
        }
    }
}


float AIScheduler::calculatescore(
    Process& p, int currenttime) {
    float predictedscore =
        (float)p.getpredictedburst()
        * 0.6f;
    float priorityscore =
        (float)(10 - p.getpriority())
        * 0.3f;
    float waitingscore =
        (float)(currenttime -
            p.getarrivaltime()) * (-0.1f);


    return predictedscore
        + priorityscore
        + waitingscore;
}

void AIScheduler::schedule(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to schedule");

        completed.clear();
        currenttime = 0;
        busytime = 0;
        int n = (int)processes.size();

        cout << "\n================================\n";
        cout << "     AI SCHEDULER ACTIVE\n";
        cout << "================================\n";
        cout << "\n[AI LEARNING PHASE]\n";
        cout << "Brain: Burst Time Predictor\n";
        cout << "Method: Exponential Moving"
            << " Average (EMA)\n";
        cout << "Formula: predicted = \n";
        cout << "(alpha * last_actual)\n";
        cout << "+ (1-alpha * last_pred)\n";
        cout << "Alpha = 0.6\n";


        cout << "\n[AI PREDICTION PHASE]\n";
        cout << "Predicting burst times\n";
        cout << "WITHOUT knowing actual burst\n\n";
        for (auto& p : processes) {

            int predicted =
                predictor.predict();
            p.setpredictedburst(predicted);


            predictor.updatehistory(
                p.getbursttime());

            cout << "P"
                << p.getprocessid()
                << " Predicted: "
                << predicted
                << " | Actual: "
                << p.getbursttime()
                << "\n";
        }


        cout << "\n[AI DECISION PHASE]\n";
        cout << "Using Dynamic Score:\n";
        cout << "Score = (predicted*0.6)\n";
        cout << "      + (priority*0.3)\n";
        cout << "      + (waiting*0.1)\n";
        cout << "Lower score runs first\n\n";


        applyaging(processes, currenttime);

        vector<bool> visited(n, false);
        int done = 0;

        while (done < n) {
            applyaging(processes,
                currenttime);


            int best = -1;
            float bestscore =
                (float)INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!visited[i] &&
                    processes[i]
                    .getarrivaltime()
                    <= currenttime) {

                    float score =
                        calculatescore(
                            processes[i],
                            currenttime);

                    if (score < bestscore) {
                        bestscore = score;
                        best = i;
                    }
                }
            }

            if (best == -1) {
                currenttime++;
                continue;
            }


            processes[best]
                .setfirstexecutiontime(
                    currenttime);


            visited[best] = true;
            int exectime =
                processes[best]
                .getbursttime();
            busytime += exectime;
            currenttime += exectime;
            processes[best]
                .setcompletiontime(
                    currenttime);


            int predictionerror = abs(
                processes[best]
                .getbursttime() -
                processes[best]
                .getpredictedburst());

            float reward;
            if (predictionerror <= 1)
                reward = 90.0f;
            else if (predictionerror <= 3)
                reward = 70.0f;
            else if (predictionerror <= 5)
                reward = 50.0f;
            else
                reward = 30.0f;
            processes[best]
                .setrewardscore(reward);

            cout << "[AI REWARD EVALUATION]\n";
            cout << "P"
                << processes[best]
                .getprocessid()
                << " | Predicted: "
                << processes[best]
                .getpredictedburst()
                << " | Actual: "
                << processes[best]
                .getbursttime()
                << " | Score: "
                << fixed
                << setprecision(1)
                << bestscore
                << " | Reward: "
                << reward << "\n";

            completed.push_back(
                processes[best]);
            done++;
        }


        predictor.displaypredictions();
        calculatemetrics();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] AI Scheduler: "
            << e.what() << "\n";
    }
}

ComplexityAnalyzer::ComplexityAnalyzer(
    float thresh) {
    threshold = thresh;
    avgburst = 0;
    variance = 0;
    processcount = 0;
}

float ComplexityAnalyzer::calcaverage(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "Empty process list");
        float total = 0;
        for (auto& p : processes) {
            total += p.getbursttime();
        }
        return total /
            (float)processes.size();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] calcaverage: "
            << e.what() << "\n";
        return 0;
    }
}

float ComplexityAnalyzer::calcvariance(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "Empty process list");
        float avg =
            calcaverage(processes);
        float var = 0;
        for (auto& p : processes) {
            float diff =
                p.getbursttime() - avg;
            var += diff * diff;
        }
        return var /
            (float)processes.size();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] calcvariance: "
            << e.what() << "\n";
        return 0;
    }
}

bool ComplexityAnalyzer::hasmixedpriorities(
    vector<Process>& processes) {
    if (processes.empty()) return false;
    int first =
        processes[0].getpriority();
    for (auto& p : processes) {
        if (p.getpriority() != first)
            return true;
    }
    return false;
}

bool ComplexityAnalyzer::hasstarvationrisk(
    vector<Process> processes) {
    if (processes.empty()) return false;
    int maxpri = 0;
    int minpri = INT_MAX;
    for (auto& p : processes) {
        if (p.getpriority() > maxpri)
            maxpri = p.getpriority();
        if (p.getpriority() < minpri)
            minpri = p.getpriority();
    }
    return (maxpri - minpri) > 3;
}

string
ComplexityAnalyzer::decidescheduler() {

    cout << "\n[ COMPLEXITY DECISION ]\n";
    cout << "Process Count : "
        << processcount << "\n";
    cout << "Avg Burst     : "
        << fixed << setprecision(2)
        << avgburst << "\n";
    cout << "Variance      : "
        << fixed << setprecision(2)
        << variance << "\n\n";

    if (processcount <= 3 &&
        variance < 5.0f) {
        cout << "Workload : SIMPLE\n";
        cout << "Decision : FCFS\n";
        cout << "Reason   : Few processes\n";
        cout << "with similar burst times\n";
        return "FCFS";
    }
    if (variance < 10.0f &&
        processcount <= 5) {
        cout << "Workload : LOW-MEDIUM\n";
        cout << "Decision : SJF\n";
        cout << "Reason   : Predictable\n";
        cout << "burst times\n";
        return "SJF";
    }

    if (processcount > 3 &&
        variance < threshold) {
        cout << "Workload : MEDIUM\n";
        cout << "Decision : Round Robin\n";
        cout << "Reason   : Fair\n";
        cout << "scheduling needed\n";
        return "RoundRobin";
    }

    cout << "Workload : HIGH\n";
    cout << "Decision : MLFQ\n";
    cout << "Reason   : Complex workload\n";
    cout << "needs dynamic levels\n";
    return "MLFQ";
}

string ComplexityAnalyzer::analyze(
    vector<Process>& processes) {
    try {
        if (processes.empty())
            throw runtime_error(
                "No processes to analyze");

        processcount =
            (int)processes.size();
        avgburst =
            calcaverage(processes);
        variance =
            calcvariance(processes);

        cout << "\n================================\n";
        cout << " RULE-BASED INTELLIGENT\n";
        cout << " DECISION SYSTEM\n";
        cout << " (Complexity Analyzer)\n";
        cout << "================================\n";
        cout << "Analyzing "
            << processcount
            << " processes...\n\n";

        cout << "[ ALGORITHM SUITABILITY ]\n";

        if (variance < 5)
            cout << "FCFS     = Suitable\n";
        else
            cout << "FCFS     = Not Optimal\n";

        if (variance < 15)
            cout << "SJF      = Suitable\n";
        else
            cout << "SJF     = Starvation"
            << " Risk\n";

        if (processcount > 2)
            cout << "RR       = Suitable\n";
        else
            cout << "RR      = Overkill\n";

        if (hasmixedpriorities(processes))
            cout << "Priority = Suitable\n";
        else
            cout << "Priority = Unnecessary\n";

        cout << "MLFQ     = Always"
            << " Suitable\n";

        return decidescheduler();
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] Analyzer: "
            << e.what() << "\n";
        return "MLFQ";
    }
}

void ComplexityAnalyzer::displayanalysis()
const {
    cout << "\n[ ANALYSIS SUMMARY ]\n";
    cout << "Processes : "
        << processcount << "\n";
    cout << "Avg Burst : "
        << avgburst << "\n";
    cout << "Variance  : "
        << variance << "\n";
}
GanttChart::GanttChart() {
    starttime = 0;
}

void GanttChart::addentry(
    int pid, int endtime) {
    entries.push_back(
        make_pair(pid, endtime));
}

void GanttChart::clear() {
    entries.clear();
    starttime = 0;
}

int GanttChart::gettotaltime() const {
    if (entries.empty()) return 0;
    return entries.back().second;
}

void GanttChart::display() const {
    try {
        if (entries.empty())
            throw runtime_error(
                "No Gantt entries");

        cout << "\n[ GANTT CHART ]\n";
        cout << "+";
        for (int i = 0;
            i < (int)entries.size();
            i++) {
            cout << "----+";
        }
        cout << "\n|";
        for (auto& e : entries) {
            cout << " P"
                << e.first << " |";
        }
        cout << "\n+";
        for (int i = 0;
            i < (int)entries.size();
            i++) {
            cout << "----+";
        }
        cout << "\n0";
        for (auto& e : entries) {
            cout << "    " << e.second;
        }
        cout << "\n";
    }
    catch (const runtime_error& e) {
        cout << "[WARNING] GanttChart: "
            << e.what() << "\n";
    }
}

CPUSimulator::CPUSimulator() {}

CPUSimulator::~CPUSimulator() {
    for (auto s : schedulers) {
        delete s;
    }
    schedulers.clear();
}

void CPUSimulator::run() {
    try {
        cout << "\n===============================\n";
        cout << " AI SIMULATED CPU SCHEDULING\n";
        cout << "HYBRID INTELLIGENT SYSTEM\n";
        cout << "================================\n";
        
        cout  << "\nTwo Intelligent Layers:\n";
        cout  << "Layer 1: Rule-Based Analyzer\n";
        cout  << "         Selects best\n";
        cout  << "         traditional scheduler\n";
        cout << "Layer 2: AI Burst Predictor\n";
        cout << "         Learns CPU burst\n";
        cout << "         behavior using EMA\n";
        cout << "================================\n";


        cout << "\nSelect input mode:\n";
        cout << "1. Manual input\n";
        cout << "2. Random generation\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice != 1 && choice != 2)
            throw invalid_argument(
                "Invalid choice."
                " Enter 1 or 2");

        if (choice == 1) {
            processes =
                generator.generatemanual();
        }
        else {
            int count;
            cout << "How many processes? ";
            cin >> count;
            if (count <= 0)
                throw invalid_argument(
                    "Count must be > 0");
            processes =
                generator.generaterandom(
                    count);
        }

        if (processes.empty())
            throw runtime_error(
                "No processes generated");

        cout << "\n[ GENERATED PROCESSES ]\n";
        generator.displayprocesses();


        string decision =
            analyzer.analyze(processes);


        Scheduler* recommended = nullptr;

        if (decision == "FCFS")
            recommended = new FCFS();
        else if (decision == "SJF")
            recommended = new SJF();
        else if (decision == "RoundRobin")
            recommended =
            new RoundRobin(3);
        else
            recommended =
            new MLFQScheduler(3);

        cout << "\n================================\n";
        cout << " RECOMMENDED: "
            << decision << "\n";
        cout << " (Selected by Rule-Based\n";
        cout << "  Intelligent Analyzer)\n";
        cout << "================================\n";

        vector<Process> rec_copy =
            processes;
        recommended->schedule(rec_copy);
        recommended->displayresults();


        gantt.clear();
        for (const auto& p : rec_copy) {
            gantt.addentry(
                p.getprocessid(),
                p.getcompletiontime());
        }
        gantt.display();

        float rec_wait =
            recommended
            ->getavgwaitingtime();
        cout << "\n================================\n";
        cout << " ALL ALGORITHMS\n";
        cout << " (For Comparison Only)\n";
        cout << "================================\n";

        schedulers.push_back(new FCFS());
        schedulers.push_back(new SJF());
        schedulers.push_back(
            new RoundRobin(3));
        schedulers.push_back(
            new PriorityScheduler());
        schedulers.push_back(
            new MLFQScheduler(3));

        for (Scheduler* s : schedulers) {
            cout << "\n Running: "
                << s->getname() << "\n";
            vector<Process> copy =
                processes;
            s->schedule(copy);
            s->displayresults();


            gantt.clear();
            for (const auto& p : copy) {
                gantt.addentry(
                    p.getprocessid(),
                    p.getcompletiontime());
            }
            gantt.display();
        }

        cout << "\n================================\n";
        cout << " AI HYBRID SCHEDULER\n";
        cout << " Layer 2: AI Burst Predictor\n";
        cout << " Independent from Traditional\n";
        cout << "================================\n";

        AIScheduler ai(3, 0.6);
        vector<Process> ai_copy =
            processes;
        ai.schedule(ai_copy);
        ai.displayresults();


        gantt.clear();
        for (const auto& p : ai_copy) {
            gantt.addentry(
                p.getprocessid(),
                p.getcompletiontime());
        }
        gantt.display();


        cout << "\n================================\n";
        cout << "     FINAL COMPARISON\n";
        cout << "================================\n";
        cout << left
            << setw(22) << "Algorithm"
            << setw(10) << "Avg WT"
            << setw(10) << "Avg TAT"
            << setw(10) << "CPU%"
            << setw(12) << "Throughput"
            << "\n";
        cout << "--------------------------------------"
            << "------------\n";

        for (Scheduler* s : schedulers) {
            string marker = "";
            if (s->getname() == decision)
                marker = "*";
            cout << left
                << setw(22)
                << s->getname() + marker
                << setw(10)
                << fixed
                << setprecision(2)
                << s->getavgwaitingtime()
                << setw(10)
                << s->getavgturnaround()
                << setw(10)
                << s->getcpuutilization()
                << setw(12)
                << s->getthroughput()
                << "\n";
        }

        cout << "--------------------------------------------"
            << "------------\n";
        cout << left
            << setw(22) << "AI Hybrid"
            << setw(10)
            << fixed << setprecision(2)
            << ai.getavgwaitingtime()
            << setw(10)
            << ai.getavgturnaround()
            << setw(10)
            << ai.getcpuutilization()
            << setw(12)
            << ai.getthroughput()
            << " <- AI\n";

        cout << "\n  Recommended by"
            << " Rule-Based Analyzer\n";


        cout << "\n================================\n";
        cout << "          VERDICT\n";
        cout << "================================\n";
        cout << "Best Traditional ("
            << decision << "): "
            << fixed << setprecision(2)
            << rec_wait << "\n";
        cout << "AI Hybrid Scheduler: "
            << fixed << setprecision(2)
            << ai.getavgwaitingtime()
            << "\n\n";

        if (ai.getavgwaitingtime() <
            rec_wait) {
            float improvement =
                ((rec_wait -
                    ai.getavgwaitingtime())
                    / rec_wait) * 100;

            cout << "AI WINS!\n";
            cout << "Improvement: "
                << fixed
                << setprecision(1)
                << improvement
                << "% better than\n";
            cout << "best traditional"
                << " algorithm\n\n";
            cout << "CONCLUSION:\n";
            cout << "AI-based prediction\n";
            cout << "demonstrates potential\n";
            cout << "improvements in adaptive\n";
            cout << "CPU scheduling under\n";
            cout << "dynamic workloads.\n";
        }
        else {
            cout << decision
                << " performs better\n";
            cout << "for this workload.\n\n";
            cout << "CONCLUSION:\n";
            cout << "For this workload size\n";
            cout << "traditional algorithms\n";
            cout << "are sufficient.\n";
            cout << "AI advantage grows with\n";
            cout << "larger complex workloads.\n";
        }

        cout << "\n================================\n";
        delete recommended;
    }
    catch (const invalid_argument& e) {
        cout << "[ERROR] Input: "
            << e.what() << "\n";
    }
    catch (const runtime_error& e) {
        cout << "[ERROR] Runtime: "
            << e.what() << "\n";
    }
    catch (...) {
        cout << "[ERROR] Unknown error"
            << " occurred\n";
    }
}
