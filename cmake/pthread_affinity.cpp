#ifdef __FreeBSD__
#include <pthread.h>
#include <pthread_np.h>
#elif defined(__APPLE__)
#include <pthread.h>
#elif defined(__linux__)
#include <pthread.h>
#elif defined(__unix__)
#include <pthread.h>
#endif

int main()
{
    cpu_set_t set{};
    CPU_ZERO(&set);
    for (int i{ 0 }; i < CPU_SETSIZE; ++i)
    {
        CPU_SET(i, &set);
        CPU_CLR(i, &set);
    }
    const pthread_t self{ pthread_self() };
    int ret{ pthread_getaffinity_np(self, sizeof(set), &set) };
    if (ret != 0)
    {
        return ret;
    }
    ret = pthread_setaffinity_np(self, sizeof(set), &set);
    if (ret != 0)
    {
        return ret;
    }
    return 0;
}
