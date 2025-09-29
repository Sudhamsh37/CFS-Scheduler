#include <iostream>
#include "src/processService.hpp"
#include <vector>
#include "src/processLog.hpp"
#include "src/cfs.hpp"
#include <fstream>

int main(int argv, char* argc[]) {
    std::vector<Process*> processes = getProcessFromJson("../processData/process.json");
    cfs scheduler;
    std::vector<ProcessLog*> logs = scheduler.schedule(processes);
    
    std::ofstream outFile("../process_schedule.csv"); // output file stream , it opens csv file if it exists other wise , it creates new one..
    
    outFile << "pid,start_time,end_time" << std::endl;
    
    for(auto processLog: logs) { // each log is ouputed into csv file..
        outFile << processLog->pid << ","
                << processLog->startTime << ","
                << processLog->endTime << std::endl;
    }
    
    outFile.close();
    return 0;
}


// Higher-priority processes "age" slower in vruntime, so they get scheduled more frequently.