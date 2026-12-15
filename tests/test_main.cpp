#include "StudentList.h"
#include "Input.h"
#include <iostream>
#include <sstream>
#include <limits>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <algorithm>
struct StudentListTestAccess {
 static std::vector<int> forward(const StudentList& l){std::vector<int> v;for(auto*n=l.head_;n;n=n->next)v.push_back(n->record.id);return v;}
 static std::vector<int> backward(const StudentList& l){std::vector<int> v;for(auto*n=l.tail_;n;n=n->prev)v.push_back(n->record.id);return v;}
 static std::size_t live(){return StudentList::Node::liveCount;}
};
int count=0;
void require(bool b,const char*m){if(!b)throw std::runtime_error(m);++count;}
int main(){try{
 using R=StudentList::Result;
 {StudentList l;require(l.size()==0&&l.validateIntegrity(),"empty integrity");require(!l.find(1)&&!l.remove(1),"empty missing");l.sortById();l.clear();l.clear();require(l.validateIntegrity(),"empty repeated operations");std::ostringstream o;l.display(o);require(o.str()=="No student records.\n","empty display");
 require(l.add({1,"Fictional Alpha",0})==R::Success,"single add");require(l.find(1)->gpa==0,"lower GPA boundary");require(l.update(1,"Fictional Beta",4)==R::Success,"upper GPA boundary");require(l.find(1)->name=="Fictional Beta","update persisted");require(l.add({1,"Other",3})==R::DuplicateId,"duplicate");require(l.size()==1,"duplicate no mutation");require(l.update(2,"Missing",2)==R::NotFound,"missing update");require(l.remove(1)&&l.size()==0&&l.validateIntegrity(),"single deletion");}
 for(auto seq:std::vector<std::vector<int>>{{1,2,3,4,5},{5,4,3,2,1},{4,1,5,2,3}}){StudentList l;for(int id:seq)require(l.add({id,"Synthetic Record",3})==R::Success,"sequence add");l.sortById();require(StudentListTestAccess::forward(l)==std::vector<int>({1,2,3,4,5}),"sort forward");require(StudentListTestAccess::backward(l)==std::vector<int>({5,4,3,2,1}),"sort backward");require(l.validateIntegrity(),"sort integrity");l.sortById();require(l.validateIntegrity(),"repeat sort");require(l.remove(1),"first deletion");require(l.remove(3),"middle deletion");require(l.remove(5),"last deletion");require(StudentListTestAccess::forward(l)==std::vector<int>({2,4}),"remaining forward");require(StudentListTestAccess::backward(l)==std::vector<int>({4,2}),"remaining backward");require(!l.remove(99),"missing delete");require(l.validateIntegrity(),"delete integrity");l.clear();require(l.size()==0&&l.validateIntegrity(),"clear");}
 require(StudentListTestAccess::live()==0,"node cleanup");
 int i=42;require(Input::parseInteger(" 2147483647 ",1,std::numeric_limits<int>::max(),i)&&i==std::numeric_limits<int>::max(),"maximum ID");for(auto s:{"","-1","+1","1x","2147483648","1.2"})require(!Input::parseInteger(s,0,std::numeric_limits<int>::max(),i),"invalid integer");require(Input::parseInteger("0",0,6,i)&&i==0,"menu zero");require(!Input::parseInteger("0",1,9,i),"record zero rejected");
 double d=9;for(auto s:{"0","4"," 3.50 ","2e0"})require(Input::parseGpa(s,d),"valid GPA");for(auto s:{"","-0.1","4.1","nan","inf","3.2junk","3,2"})require(!Input::parseGpa(s,d),"invalid GPA");require(!Input::validGpa(std::numeric_limits<double>::quiet_NaN()),"NaN");require(!Input::validGpa(std::numeric_limits<double>::infinity()),"infinity");
 require(Input::validName("A"),"one character");require(Input::validName(std::string(100,'a')),"100 characters");require(!Input::validName(std::string(101,'a')),"101 characters");require(Input::validName(u8"Fictional José"),"UTF8 name");for(const auto&s:std::vector<std::string>{""," A","A ","A\nB",std::string("\x80",1),std::string("\xc0\xaf",2),std::string("\xe2\x82",2),std::string("\xed\xa0\x80",3),std::string("\xf4\x90\x80\x80",4)})require(!Input::validName(s),"invalid UTF8/name");
 {StudentList l;require(l.add({0,"Name",3})==R::InvalidRecord,"bad ID");require(l.add({1,"",3})==R::InvalidRecord,"empty name");require(l.add({1,"Name",4.1})==R::InvalidRecord,"bad GPA record");require(l.size()==0,"invalid insert unchanged");l.add({1,"Name",3});require(l.update(1,"New",-1)==R::InvalidRecord&&l.find(1)->name=="Name","invalid update atomic");}
 {std::istringstream in("bad\n3\n");std::ostringstream out;require(Input::readInteger(in,out,"Choice: ",0,6)==3,"retry integer");require(!Input::readInteger(in,out,"Choice: ",0,6),"integer EOF");}
 {std::istringstream in("");std::ostringstream out;require(!Input::readName(in,out),"name EOF");require(!Input::readGpa(in,out),"GPA EOF");}
 require(StudentListTestAccess::live()==0,"final cleanup");std::cout<<"PASS: "<<count<<" assertions; all nodes released\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL after "<<count<<" assertions: "<<e.what()<<"\n";return 1;}}
