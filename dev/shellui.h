#ifndef WELCOMEHUB_SHELLUI_H
#define WELCOMEHUB_SHELLUI_H

#include <stddef.h>
#include <sys/types.h>

/* Find a process by its name (e.g. "SceShellUI"). Returns its pid, or -1. */
pid_t welcomehub_find_pid(const char *process_name);

/* Restart SceShellUI (the Home screen) so it re-reads app.db and lists the Welcome
 * Hub without signing out and in again. The jailbreak is kept: only the UI process
 * is killed and the system launch daemon respawns it. Blocks until the new process
 * is up (about 10 s at most). Returns 0 on success. */
int welcomehub_restart_shellui(char *error_message, size_t error_message_size);

#endif
