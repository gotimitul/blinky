/**
 * @file supervisor_thread.h
 * @brief RTOS thread for monitoring application thread health
 * @author Mitul Goti
 * @version 1.0
 * @date 2025-06-17
 * @defgroup supervisor_thread Supervisor Thread
 *
 * @{
 */

#ifndef __SUPERVISOR_THREAD_H
#define __SUPERVISOR_THREAD_H

#include "cmsis_os2.h"
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

#ifdef __cplusplus

constexpr std::size_t SUPERVISOR_MAX_THREADS = 8U;

/**
 * @class SupervisorThread
 * @brief RTOS thread that monitors registered threads and logs periodic heartbeats
 *
 * Registers application thread IDs and periodically checks their CMSIS-RTOS2
 * state. Logs warnings for inactive, error, or terminated threads and emits a
 * heartbeat message at a configurable interval.
 */
class SupervisorThread {
private:
  static void thread_entry(void *argument);
  void run(void);
  void checkThreadHealth(osThreadId_t id);

  osThreadId_t thread_id = nullptr;

  std::array<osThreadId_t, SUPERVISOR_MAX_THREADS> monitored_ids{};
  std::size_t monitored_count = 0U;

  std::atomic_uint8_t heartbeat{0U};

  uint64_t stack[256] __attribute__((aligned(64)));
  uint64_t cb[32] __attribute__((aligned(64)));
  osThreadAttr_t thread_attr{};

  static constexpr std::uint32_t HEARTBEAT_INTERVAL_MS = 1000U;

public:
  SupervisorThread();
  ~SupervisorThread() = default;

  /**
   * @brief Register a thread ID for health monitoring
   * @param id CMSIS-RTOS2 thread ID to monitor
   * @return true if registered, false if the registry is full or id is null
   */
  bool registerThread(osThreadId_t id);

  void start(void);

  osThreadId_t getThreadId(void) const { return thread_id; }
};

extern "C" {
#endif

#ifdef __cplusplus
}
#endif

#endif /* __SUPERVISOR_THREAD_H */

/** @} */ // end of supervisor_thread
