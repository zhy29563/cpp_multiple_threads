# 指定最低的CMAKE版本
CMAKE_MINIMUM_REQUIRED(VERSION 3.14 FATAL_ERROR)

# 创建项目
PROJECT(cpp_multiple_threads LANGUAGES CXX)

# 查找线程库（Threads::Threads 在 Linux/GCC 下传播 -pthread 编译与链接标志）
FIND_PACKAGE(Threads REQUIRED)

# 指定CPLUSPLUS标准
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_STANDARD 17)
SET(CMAKE_C_STANDARD 11)
SET(CMAKE_C_STANDARD_REQUIRED ON)

# 统一创建示例可执行文件并链接线程库
FUNCTION(ADD_THREAD_EXAMPLE TARGET_NAME SOURCE_FILE)
    ADD_EXECUTABLE(${TARGET_NAME} ${SOURCE_FILE})
    TARGET_LINK_LIBRARIES(${TARGET_NAME} PRIVATE Threads::Threads)
ENDFUNCTION()

#######################################################################################################################
# 多线程高级接口（async）
#######################################################################################################################
# 启动无参无返回值的可调用对象
ADD_THREAD_EXAMPLE(001_async_start_global_function sources/001_async_start_global_function.cpp)
ADD_THREAD_EXAMPLE(002_async_start_member_function sources/002_async_start_member_function.cpp)
ADD_THREAD_EXAMPLE(003_async_start_function_object sources/003_async_start_function_object.cpp)
ADD_THREAD_EXAMPLE(004_async_start_lambda_expression sources/004_async_start_lambda_expression.cpp)

# 启动有参无返回值的可调用对象
ADD_THREAD_EXAMPLE(005_async_start_global_function sources/005_async_start_global_function.cpp)
ADD_THREAD_EXAMPLE(006_async_start_member_function sources/006_async_start_member_function.cpp)
ADD_THREAD_EXAMPLE(007_async_start_function_object sources/007_async_start_function_object.cpp)
ADD_THREAD_EXAMPLE(008_async_start_lambda_expression sources/008_async_start_lambda_expression.cpp)

# 启动无参有返回值的可调用对象
ADD_THREAD_EXAMPLE(009_async_start_global_function sources/009_async_start_global_function.cpp)
ADD_THREAD_EXAMPLE(010_async_start_member_function sources/010_async_start_member_function.cpp)
ADD_THREAD_EXAMPLE(011_async_start_function_object sources/011_async_start_function_object.cpp)
ADD_THREAD_EXAMPLE(012_async_start_lambda_expression sources/012_async_start_lambda_expression.cpp)

# 启动有参有返回值的可调用对象
ADD_THREAD_EXAMPLE(013_async_start_global_function sources/013_async_start_global_function.cpp)
ADD_THREAD_EXAMPLE(014_async_start_member_function sources/014_async_start_member_function.cpp)
ADD_THREAD_EXAMPLE(015_async_start_function_object sources/015_async_start_function_object.cpp)
ADD_THREAD_EXAMPLE(016_async_start_lambda_expression sources/016_async_start_lambda_expression.cpp)

# 异常处理
ADD_THREAD_EXAMPLE(018_async_exception sources/018_async_exception.cpp)

# 启动策略
ADD_THREAD_EXAMPLE(020_async_launch_async sources/020_async_launch_async.cpp)
ADD_THREAD_EXAMPLE(021_async_launch_deferred sources/021_async_launch_deferred.cpp)
ADD_THREAD_EXAMPLE(022_async_launch_default sources/022_async_launch_default.cpp)

#######################################################################################################################
# 裸 std::thread 基础
#######################################################################################################################
ADD_THREAD_EXAMPLE(024_thread_basic_join sources/024_thread_basic_join.cpp)
ADD_THREAD_EXAMPLE(025_thread_join_vs_detach sources/025_thread_join_vs_detach.cpp)
ADD_THREAD_EXAMPLE(026_thread_pass_parameters sources/026_thread_pass_parameters.cpp)
ADD_THREAD_EXAMPLE(027_thread_this_thread sources/027_thread_this_thread.cpp)

#######################################################################################################################
# 同步原语
#######################################################################################################################
ADD_THREAD_EXAMPLE(029_data_race sources/029_data_race.cpp)
ADD_THREAD_EXAMPLE(030_mutex_lock_guard sources/030_mutex_lock_guard.cpp)
ADD_THREAD_EXAMPLE(031_unique_lock sources/031_unique_lock.cpp)
ADD_THREAD_EXAMPLE(032_atomic sources/032_atomic.cpp)
ADD_THREAD_EXAMPLE(033_condition_variable sources/033_condition_variable.cpp)

#######################################################################################################################
# future 进阶
#######################################################################################################################
ADD_THREAD_EXAMPLE(035_promise sources/035_promise.cpp)
ADD_THREAD_EXAMPLE(036_packaged_task sources/036_packaged_task.cpp)
ADD_THREAD_EXAMPLE(037_shared_future sources/037_shared_future.cpp)
ADD_THREAD_EXAMPLE(038_future_wait sources/038_future_wait.cpp)
ADD_THREAD_EXAMPLE(039_std_ref sources/039_std_ref.cpp)

#######################################################################################################################
# C++17 并发特性
#######################################################################################################################
ADD_THREAD_EXAMPLE(041_shared_mutex sources/041_shared_mutex.cpp)
ADD_THREAD_EXAMPLE(042_scoped_lock sources/042_scoped_lock.cpp)
ADD_THREAD_EXAMPLE(043_atomic_is_always_lock_free sources/043_atomic_is_always_lock_free.cpp)
ADD_THREAD_EXAMPLE(044_parallel_algorithms sources/044_parallel_algorithms.cpp)
