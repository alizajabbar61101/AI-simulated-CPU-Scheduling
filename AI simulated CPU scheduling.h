#ifndef AI_CPU_SCHEDULING_H
#define AI_CPU_SCHEDULING_H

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

using namespace std;

class Process {
private:
    int processid;
    int arrivaltime;
    int bursttime;
    int remainingtime;
    int priority;
    int completiontime;
    int waitingtime;
    int turnaroundtime;
    int predictedburst;
    float rewardscore;
    int firstexecutiontime;

public:
    Process(int id, int arrival,
        int burst, int pri = 0);

    int getprocessid() const;
    int getarrivaltime() const;
    int getbursttime() const;
    int getremainingtime() const;
    int getpriority() const;
    int getcompletiontime() const;
    int getwaitingtime() const;
    int getturnaroundtime() const;
    int getpredictedburst() const;
    float getrewardscore() const;
    int getfirstexecutiontime() const;

    void setremainingtime(int t);
    void setpriority(int p);
    void setcompletiontime(int t);
    void setwaitingtime(int t);
    void setturnaroundtime(int t);
    void setpredictedburst(int t);
    void setrewardscore(float r);
    void setfirstexecutiontime(int t);

    void calculateturnaround();
    void calculatewaiting();
    void display() const;
};

class ReadyQueue {
private:
    vector<Process> processes;

public:
    void addprocess(const Process& p);
    void removeprocess(int pid);
    Process& getprocess(int index);
    int getsize() const;
    bool isempty() const;
    void sortbyarrival();
    void sortbyburst();
    void sortbypriority();
    void sortbypredictedburst();
    void displayall() const;
};

class ProcessGenerator {
private:
    vector<Process> processes;

public:
    ProcessGenerator();

    vector<Process> generatemanual();

    vector<Process> generaterandom(
        int count);

    void displayprocesses() const;
};

class Scheduler {
protected:
    ReadyQueue readyqueue;
    int currenttime;
    vector<Process> completed;
    int busytime;

public:
    Scheduler();
    virtual ~Scheduler();

    virtual void schedule(
        vector<Process>& processes) = 0;

    virtual string getname() const = 0;

    void loadprocesses(
        vector<Process>& processes);

    void calculatemetrics();

    void displayresults() const;

    float getavgwaitingtime() const;
    float getavgturnaround() const;
    float getcpuutilization() const;
    float getthroughput() const;
    float getavgresponsetime() const;
};

class FCFS : public Scheduler {
public:
    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;
};

class SJF : public Scheduler {
public:
    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;
};

class RoundRobin : public Scheduler {
private:
    int quantum;

public:
    RoundRobin(int q = 3);

    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;

    void setquantum(int q);
    int getquantum() const;
};

class PriorityScheduler
    : public Scheduler {
public:
    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;

    void applyaging(
        vector<Process>& processes,
        int currenttime);
};

class MLFQScheduler : public Scheduler {
private:
    int levels;
    vector<queue<int>> queues;
    vector<int> quantums;

public:
    MLFQScheduler(int lev = 3);

    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;

    void demoteprocess(int& level);
};

class BurstPredictor {
private:
    double alpha;
    int previousprediction;
    vector<int> history;
    vector<int> predictions;

public:
    BurstPredictor(
        double a = 0.6,
        int initial = 5);

    int predict();

    void updatehistory(
        int actualburst);

    float getaccuracy() const;

    void reset();

    void displaypredictions() const;

    int getlastprediction() const;
};

class AIScheduler : public Scheduler {
private:
    BurstPredictor predictor;
    int quantum;

    float calculatescore(
        Process& p,
        int currenttime);

public:
    AIScheduler(
        int q = 3,
        double alpha = 0.6);

    void schedule(
        vector<Process>& processes)
        override;

    string getname() const override;

    void applyaging(
        vector<Process>& processes,
        int currenttime);
};

class ComplexityAnalyzer {
private:
    float avgburst;
    float variance;
    float threshold;
    int processcount;

public:
    ComplexityAnalyzer(
        float thresh = 15.0f);

    string analyze(
        vector<Process>& processes);

    float calcaverage(
        vector<Process>& processes);

    float calcvariance(
        vector<Process>& processes);

    bool hasmixedpriorities(
        vector<Process>& processes);

    bool hasstarvationrisk(
        vector<Process> processes);

    string decidescheduler();

    void displayanalysis() const;
};

class GanttChart {
private:
    vector<pair<int, int>> entries;
    int starttime;

public:
    GanttChart();

    void addentry(
        int pid,
        int endtime);

    void display() const;

    void clear();

    int gettotaltime() const;
};

class CPUSimulator {
private:
    vector<Scheduler*> schedulers;
    ProcessGenerator generator;
    ComplexityAnalyzer analyzer;
    GanttChart gantt;
    vector<Process> processes;

public:
    CPUSimulator();
    ~CPUSimulator();

    void run();
};

#endif