#ifndef KLIST_HPP
#define KLIST_HPP

#include <iterator>
#include <list>

namespace kb {

	using index = size_t;

	template <typename T>
	class KList: public std::list<T> {
		public:
		KList() = default;

  		typename KList<T>::iterator getIterator(kb::index i) const
    	{
    		if( this->size() == 0 || i >= this->size() ) {return this->end();}
      		return std::next(this->begin(), i);
    	}

   		typename KList<T>::iterator getIterator(kb::index i)
     	{
     		if( this->size() == 0 || i >= this->size() ) {return this->end();}
       		return std::next(this->begin(), i);
     	}
	};
}

#endif
