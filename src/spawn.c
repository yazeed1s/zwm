/*
 * BSD 2-Clause License
 * Copyright (c) 2024, Yazeed Alharthi
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *	  1. Redistributions of source code must retain the above copyright
 *	  notice, this list of conditions and the following disclaimer.
 *
 *	  2. Redistributions in binary form must reproduce the above copyright
 *	  notice, this list of conditions and the following disclaimer in the
 *	  documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
 * TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "spawn.h"
#include "helper.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void
reap_children(int sig)
{
	(void)sig;
	/* waitpid changes errno, do not leak that into the interrupted code */
	const int saved = errno;
	while (waitpid(-1, NULL, WNOHANG) > 0);
	errno = saved;
}

void
init_child_reaping(void)
{
	struct sigaction sa = {0};
	sa.sa_handler		= reap_children;
	sa.sa_flags			= SA_RESTART | SA_NOCLDSTOP;
	sigaction(SIGCHLD, &sa, NULL);

	/* children that exited before this point, e.g. started by .xinitrc */
	while (waitpid(-1, NULL, WNOHANG) > 0);
}

static void
exec_child(char *const argv[])
{
	execvp(argv[0], argv);
	perror(argv[0]);
	_exit(EXIT_FAILURE);
}

int
spawn(char *const argv[])
{
	if (argv == NULL || argv[0] == NULL) {
		_LOG_(ERROR, "nothing to run");
		return -1;
	}

	pid_t pid = fork();
	if (pid < 0) {
		_LOG_(ERROR, "fork failed: %s", strerror(errno));
		return -1;
	}

	if (pid == 0) {
		/* detach from the terminal zwm runs in */
		setsid();
		exec_child(argv);
	}

	return 0;
}
