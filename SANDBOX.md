# Running on an isolated ARM64 host

An out-of-bounds load can kill a test process. The guard-page test deliberately places inaccessible memory next to the input. A disposable VM also keeps build tools and test files separate from a daily development machine.

For an optional AWS run, use an existing disposable Graviton Linux VM with a C compiler, Make, and a UTF-8 locale. Use an unprivileged account with no instance role or application secrets. The commands below copy tracked source only. Replace `arm-dev` with an SSH alias you control.

```sh
git rev-parse HEAD
git archive --prefix=kernels/ HEAD | ssh arm-dev 'd=$(mktemp -d) && cd "$d" && tar xf - && cd kernels && uname -sm && cc --version && make test'
```

Record the revision, host type, compiler, exit status and test output together. Terminate disposable resources after use. This procedure describes a possible run. No AWS transfer or execution is claimed.
