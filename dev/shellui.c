/*
 * shellui.c - restart SceShellUI so Home lists the Welcome Hub right away.
 *
 * Home reads the app database when SceShellUI starts, so after the hub's row is
 * made visible the console would otherwise need a sign-out / sign-in. Killing
 * SceShellUI is safe: the launch daemon respawns it, and the kernel (and so the
 * jailbreak) is not touched.
 *
 * The kill needs raised credentials, so they are raised for that one call and put
 * back right after.
 */
#include <errno.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/sysctl.h>

#include <ps5/kernel.h>

#include "shellui.h"

#define SHELLUI_NAME          "SceShellUI"
/* Offset of the pid inside a raw kinfo_proc record on the PS5. */
#define KINFO_PROC_PID_OFFSET 72
#define RESTART_POLL_MS       100
#define RESTART_TIMEOUT_MS    10000

static int
contains_name(const uint8_t *record, int size, const char *name, size_t name_len) {
	int i;

	for(i = 0; i + (int)name_len + 1 <= size; i++) {
		if(record[i] == (uint8_t)name[0] && !memcmp(record + i, name, name_len) &&
		   record[i + name_len] == '\0') {
			return 1;
		}
	}
	return 0;
}

pid_t
welcomehub_find_pid(const char *process_name) {
	int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PROC, 0};
	pid_t self = getpid();
	pid_t found = -1;
	size_t size = 0;
	size_t name_len = strlen(process_name);
	uint8_t *buffer;
	uint8_t *p;

	if(name_len == 0 || sysctl(mib, 4, NULL, &size, NULL, 0) != 0) {
		return -1;
	}
	/* The table can grow between the two calls. */
	size += size / 8 + 4096;
	buffer = malloc(size);
	if(!buffer) {
		return -1;
	}
	if(sysctl(mib, 4, buffer, &size, NULL, 0) != 0) {
		free(buffer);
		return -1;
	}

	for(p = buffer; p + sizeof(int) <= buffer + size;) {
		int record_size = *(int *)p;
		pid_t pid;

		if(record_size <= KINFO_PROC_PID_OFFSET + (int)sizeof(pid_t) ||
		   p + record_size > buffer + size) {
			break;
		}
		pid = *(pid_t *)(p + KINFO_PROC_PID_OFFSET);
		if(pid != self && contains_name(p, record_size, process_name, name_len)) {
			found = pid;
		}
		p += record_size;
	}

	free(buffer);
	return found;
}

/* SIGKILL a system process with raised credentials. Returns 0 on success. */
static int
kill_system_process(pid_t pid) {
	uint8_t full_caps[16];
	uint8_t saved_caps[16];
	pid_t self = getpid();
	uint64_t saved_authid;
	int result;

	memset(full_caps, 0xff, sizeof full_caps);
	saved_authid = kernel_get_ucred_authid(self);
	if(!saved_authid || kernel_get_ucred_caps(self, saved_caps) != 0) {
		return -1;
	}
	if(kernel_set_ucred_authid(self, 0x4800000000010003l) != 0) {
		return -1;
	}
	if(kernel_set_ucred_caps(self, full_caps) != 0) {
		kernel_set_ucred_authid(self, saved_authid);
		return -1;
	}

	result = kill(pid, SIGKILL);

	kernel_set_ucred_authid(self, saved_authid);
	kernel_set_ucred_caps(self, saved_caps);
	return result;
}

int
welcomehub_restart_shellui(char *error_message, size_t error_message_size) {
	pid_t old_pid = welcomehub_find_pid(SHELLUI_NAME);
	int waited_ms;

	if(old_pid < 0) {
		snprintf(error_message, error_message_size, SHELLUI_NAME " was not found.");
		return -1;
	}
	if(kill_system_process(old_pid) != 0) {
		snprintf(error_message, error_message_size,
				 "Could not restart " SHELLUI_NAME ": %s. Sign out and in again instead.",
				 errno ? strerror(errno) : "no permission");
		return -1;
	}

	for(waited_ms = 0; waited_ms < RESTART_TIMEOUT_MS; waited_ms += RESTART_POLL_MS) {
		pid_t pid;

		usleep(RESTART_POLL_MS * 1000);
		pid = welcomehub_find_pid(SHELLUI_NAME);
		if(pid > 0 && pid != old_pid) {
			return 0;
		}
	}

	snprintf(error_message, error_message_size,
			 SHELLUI_NAME " did not come back within %d s.", RESTART_TIMEOUT_MS / 1000);
	return -1;
}
