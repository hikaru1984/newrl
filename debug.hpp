#ifndef DEBUG_HPP
#define DEBUG_HPP

#ifdef DEBUG
#include <iostream>
#define debug_print(d) { std::cout <<  __FILE__ << ": " << __LINE__ << " " << __PRETTY_FUNCTION__ << "(): " << d << std::endl; }
#else
#define debug_print(d) { (void)0; }
#endif

#endif
