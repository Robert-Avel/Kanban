#ifndef SUPER_TASK_HPP
#define SUPER_TASK_HPP

#include "Task.hpp"
#include <cstddef>
#include <list>



namespace kb {

    	using index = size_t;

     	class SuperTask {
       		std::string title;
        	std::string description;

         	std::list<kb::Task> sub_tsk;

			inline bool deletable(const kb::Task t, bool force) {return t.getMark() || force;}
		    bool duplicated(const std::string& title);

			// CENTRALIZAR GETTERS DE ITERATORS

			std::list<kb::Task>::iterator getIterator(kb::index i);
			std::list<kb::Task>::iterator endIterator();

		    public:
	            SuperTask() = delete;
	            SuperTask(std::string title_, std::string description_):
	            title(title_), description(description_) {}

	            void setTitle(std::string title_) {this->title = title_;}
	            const std::string& getTitle() const {return this->title;}

	            void setDescription(std::string description_) {this->description = description_;}
	            const std::string& getDescription() const {return this->description;}

	            std::pair<index, Task*> newSubTask(kb::Task tsk);

	            bool deleteSubTask(index index, bool force);
	            bool deleteSubTask(std::string title, bool force);

	            std::pair<index, Task*> getTask(std::string title);
	            Task* getTask(index index);

	            void clear() {sub_tsk.clear();}

	            bool Markable() const;
				bool getMark() const;

	            auto begin() const {return sub_tsk.cbegin();}
	            auto end() const {return sub_tsk.cend();}

	            auto begin() {return sub_tsk.begin();}
	            auto end() {return sub_tsk.end();}

	            size_t size() const {return sub_tsk.size();}
    	};
};

#endif
