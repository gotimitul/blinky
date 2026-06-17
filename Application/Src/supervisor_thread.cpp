/**
 * @file supervisor_thread.cpp
 * @brief Implementation of the SupervisorThread health-monitoring module
 * @author Mitul Goti
 * @version 1.0
 * @date 2025-06-17
 * @ingroup supervisor_thread
 *
 * @details
 *   Implements a dedicated RTOS thread that monitors the health of registered
 *   application threads. The supervisor logs warnings when a monitored thread is
 *   inactive, in error, or terminated, and emits a periodic heartbeat via
 *   LogRouter. All RTOS objects use static allocation.
 */

#include "supervisor_thread.h"
#include "log_router.h"
#include "stdio.h"
#include <string_view>

/**
 * @brief Construct the supervisor thread object and configure static attributes
 */
SupervisorThread::SupervisorThread() {
  thread_attr = {
      .name = "supervisor",
      .attr_bits = 0U,
      .cb_mem = cb,
      .cb_size = sizeof(cb),
      .stack_mem = stack,
      .stack_size = sizeof(stack),
      .priority = osPriorityLow2,
      .tz_module = 0U,
  };
}

/**
 * @brief Register a thread ID for periodic health monitoring
 * @param id CMSIS-RTOS2 thread ID to monitor
 * @return true if registered successfully
 */
bool SupervisorThread::registerThread(osThreadId_t id) {
  if (id == nullptr || monitored_count >= SUPERVISOR_MAX_THREADS) {
    return false;
  }
  monitored_ids[monitored_count] = id;
  monitored_count++;
  return true;
}

/**
 * @brief Create and start the supervisor RTOS thread
 */
void SupervisorThread::start(void) {
  thread_id = osThreadNew(thread_entry, this, &thread_attr);
  if (thread_id == nullptr) {
#if defined(DEBUG) && !defined(FS_LOG)
    printf("Failed to create supervisor thread: %s, %d\r\n", __FILE__, __LINE__);
#elif defined(RUN_TIME)
    LogRouter::getInstance().log(
        "Program Fault: Failed to create supervisor thread\r\n");
#endif
  }
}

/**
 * @brief Static CMSIS-RTOS2 thread entry point
 * @param argument Pointer to the SupervisorThread instance
 */
void SupervisorThread::thread_entry(void *argument) {
  if (argument == nullptr) {
#if defined(DEBUG) && !defined(FS_LOG)
    printf("SupervisorThread::thread_entry: argument is null: %s, %d\r\n",
           __FILE__, __LINE__);
#elif defined(RUN_TIME)
    LogRouter::getInstance().log(
        "Program Fault: SupervisorThread::thread_entry: argument is null\r\n");
#endif
    osThreadExit();
  }
  static_cast<SupervisorThread *>(argument)->run();
}

/**
 * @brief Check a single thread's state and log if unhealthy
 * @param id CMSIS-RTOS2 thread ID to check
 */
void SupervisorThread::checkThreadHealth(osThreadId_t id) {
  const osThreadState_t state = osThreadGetState(id);
  if (state == osThreadInactive || state == osThreadError ||
      state == osThreadTerminated) {
    const std::string_view name = osThreadGetName(id);
#if defined(DEBUG) && !defined(FS_LOG)
    printf("%s thread not running!\r\n", name.data());
#endif
    LogRouter::getInstance().log("%s thread state is %d!\r\n", name.data(),
                                 state);
  }
}

/**
 * @brief Main supervisor loop: health checks and heartbeat logging
 */
void SupervisorThread::run(void) {
  for (;;) {
    for (std::size_t i = 0U; i < monitored_count; i++) {
      if (monitored_ids[i] != nullptr) {
        checkThreadHealth(monitored_ids[i]);
      }
    }
    heartbeat.fetch_add(1U);
    LogRouter::getInstance().log("Supervisor: Heartbeat %d\r\n",
                                 heartbeat.load());
    osDelay(HEARTBEAT_INTERVAL_MS);
  }
}
