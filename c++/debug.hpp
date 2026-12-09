#ifndef NDEBUG
#define DBG(x) std::cout  << __FILE__ << ":" << __LINE__ << " " << x << std::endl
#else
#define DBG(x)
#endif