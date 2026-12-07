#include "../src/scheduler.hpp"
#include <iostream>
#include <random>
int checks=0;
void check(bool ok){++checks;if(!ok)throw std::runtime_error("Assertion failed: "+std::to_string(checks));}
int main(){using namespace lab;std::vector<Process> sample={{"P1",0,5,2},{"P2",1,2,1},{"P3",2,1,0}};
 auto f=simulate(sample,"FCFS");check(f.metrics[0].completion==5);check(f.metrics[1].completion==7);check(f.metrics[2].completion==8);
 auto s=simulate(sample,"SJF");check(s.metrics[2].completion==6);check(s.metrics[1].completion==8);
 auto pre=simulate(sample,"SRTF");check(pre.metrics[1].completion==3);check(pre.metrics[2].completion==4);check(pre.metrics[0].completion==8);
 auto rr=simulate(sample,"RR",2);check(rr.metrics[1].completion==4);check(rr.metrics[2].completion==5);check(rr.metrics[0].completion==8);
 auto pr=simulate(sample,"Priority");check(pr.metrics[2].completion==6);check(pr.metrics[1].completion==8);
 auto idle=simulate({{"X",5,2,1}},"RR");check(idle.timeline.front().id=="Idle");check(idle.makespan==7);check(idle.metrics[0].waiting==0);
 try{simulate({},"FCFS");check(false);}catch(const std::invalid_argument&){check(true);}
 std::mt19937 rng(42);for(int k=0;k<100;++k){std::vector<Process> p;for(int i=0;i<8;++i)p.push_back({"P"+std::to_string(i),int(rng()%20),int(rng()%15+1),int(rng()%5)});for(auto alg:{"FCFS","SJF","SRTF","RR","Priority"}){auto r=simulate(p,alg,3);int end=0;for(auto x:r.timeline){check(x.start==end&&x.end>x.start);end=x.end;}check(end==r.makespan);for(int i=0;i<8;++i){int used=0,first=-1,last=-1;for(auto x:r.timeline)if(x.id==p[i].id){check(x.start>=p[i].arrival);used+=x.end-x.start;if(first<0)first=x.start;last=x.end;}auto m=r.metrics[i];check(used==p[i].burst);check(m.completion==last);check(m.response==first-p[i].arrival);check(m.waiting==m.turnaround-p[i].burst&&m.waiting>=0);}}}std::cout<<checks<<" assertions passed\n";}
