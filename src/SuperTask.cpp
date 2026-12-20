#include "SuperTask.hpp"
#include "Task.hpp"
#include <cstdint>



std::list<kb::Task>::iterator kb::SuperTask::endIterator() {return this->sub_tsk.end();}


bool kb::SuperTask::duplicated(const std::string& title) {
   	for(auto& t: sub_tsk) {
       	if (t.getTitle() == title) {
           	return true;
       	}
   	}
    return false;
}


kb::Task* kb::SuperTask::getTask(size_t index) {
	auto it = this->sub_tsk.getIterator(index);
	if(it == this->endIterator()) {return nullptr;}
    return &*it;
}


std::pair<size_t, kb::Task*> kb::SuperTask::getTask(std::string title) {
   	size_t i = 0;
   	for(auto& t: sub_tsk) {
       	if (t.getTitle() == title) {
           	return { i , &t };
       	}
        i++;
    }
    return {SIZE_MAX, nullptr};
}


std::pair<size_t, kb::Task*> kb::SuperTask::newSubTask(kb::Task tsk) {
    auto t = this->getTask(tsk.getTitle());
    if(t.second != nullptr) {return {SIZE_MAX, nullptr};}

    sub_tsk.push_back(tsk);
    return getTask(tsk.getTitle());
}


bool kb::SuperTask::deleteSubTask(size_t index, bool force) {
	auto it = sub_tsk.getIterator(index);
	if(it == this->endIterator()) {return false;}
	if(!deletable(*it, force)) {return false;}
	sub_tsk.erase(it);
	return true;
}

bool kb::SuperTask::deleteSubTask(std::string title, bool force) {
	auto it = sub_tsk.cbegin();
	while(it != sub_tsk.cend()) {
        if(title == it->getTitle()) {
	       	if(!deletable(*it, force)) {return false;}
	        sub_tsk.erase(it);
	        return true;
        }
        it++;
    }
    return false;
}

bool kb::SuperTask::Markable() const {
	if(this->sub_tsk.empty()) {return false;}

	for(auto& t: sub_tsk) {
        if (!t.getMark()) {
            return false;
        }
    }
    return true;
}


bool kb::SuperTask::getMark() const {
	return this->Markable();
}
