#pragma once
#include <algorithm>
#include <deque>
#include <stdexcept>
#include <string>
#include <vector>
namespace lab {
struct Process {std::string id; int arrival, burst, priority;};
struct Slice {std::string id; int start,end;};
struct Metric {std::string id; int completion, waiting, turnaround, response;};
struct Result {std::vector<Slice> timeline; std::vector<Metric> metrics; double avgWait=0,avgTurn=0,avgResponse=0,utilization=0; int makespan=0;};
inline Result simulate(const std::vector<Process>& p,const std::string& policy,int quantum=3) {
 if(p.empty()||p.size()>30||quantum<1||quantum>100) throw std::invalid_argument("Invalid workload or quantum");
 if(policy!="FCFS"&&policy!="SJF"&&policy!="SRTF"&&policy!="RR"&&policy!="Priority") throw std::invalid_argument("Unknown policy");
 int n=static_cast<int>(p.size()); std::vector<int> rem(n),first(n,-1),done(n,-1),order(n); int busy=0;
 for(int i=0;i<n;++i){if(p[i].id.empty()||p[i].id=="Idle"||p[i].arrival<0||p[i].arrival>1000||p[i].burst<1||p[i].burst>100||p[i].priority<0||p[i].priority>100) throw std::invalid_argument("Invalid process"); for(int j=0;j<i;++j) if(p[i].id==p[j].id) throw std::invalid_argument("Duplicate ID"); rem[i]=p[i].burst; busy+=rem[i];order[i]=i;}
 std::stable_sort(order.begin(),order.end(),[&](int a,int b){return p[a].arrival<p[b].arrival;});
 Result r; int t=0, completed=0, next=0, running=-1, used=0; std::deque<int> ready;
 auto add=[&](){while(next<n && p[order[next]].arrival<=t)ready.push_back(order[next++]);};
 auto append=[&](const std::string& id,int end){if(!r.timeline.empty()&&r.timeline.back().id==id&&r.timeline.back().end==t)r.timeline.back().end=end;else r.timeline.push_back({id,t,end});t=end;};
 while(completed<n){add(); if(running>=0 && policy=="RR" && used==quantum){ready.push_back(running);running=-1;}
  if(running>=0 && policy=="SRTF"&&!ready.empty()){auto best=std::min_element(ready.begin(),ready.end(),[&](int a,int b){return rem[a]<rem[b];});if(rem[*best]<rem[running]){int old=running;running=*best;ready.erase(best);ready.push_back(old);}}
  if(running<0){if(ready.empty()){append("Idle",p[order[next]].arrival);continue;}auto it=ready.begin();if(policy=="SJF"||policy=="SRTF"||policy=="Priority")it=std::min_element(ready.begin(),ready.end(),[&](int a,int b){int x=policy=="Priority"?p[a].priority:rem[a],y=policy=="Priority"?p[b].priority:rem[b];return x<y;});running=*it;ready.erase(it);used=0;}
  if(first[running]<0)first[running]=t;append(p[running].id,t+1);++used;if(--rem[running]==0){done[running]=t;++completed;running=-1;}
 }
 for(int i=0;i<n;++i){int turn=done[i]-p[i].arrival,wait=turn-p[i].burst,resp=first[i]-p[i].arrival;r.metrics.push_back({p[i].id,done[i],wait,turn,resp});r.avgWait+=wait;r.avgTurn+=turn;r.avgResponse+=resp;}
 r.avgWait/=n;r.avgTurn/=n;r.avgResponse/=n;r.makespan=t;r.utilization=100.0*busy/t;return r;
}
}
