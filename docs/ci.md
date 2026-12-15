# Continuous integration

[Workflow source](../.github/workflows/verify.yml) · [Verified hosted run](https://github.com/itzkjha/student-record-management/actions/runs/49537912559)

The initial hosted Verify run passed on December 15, 2026 for commit `4ebf0f654a5e87a3b24b1b1e621c6710de189620`. C++17 build passed; 109 assertions passed normally and the same 109 passed under ASan/UBSan, with all nodes released.

## Configured job

`CXX=clang++ SANITIZE=1 ./build.sh`.

The workflow uses ubuntu-24.04, a 20-minute timeout, contents: read, push/pull_request/workflow_dispatch triggers and checkout with persist-credentials: false. It does not deploy or distribute release binaries and needs no repository secrets. Documentation updates can produce later runs; use the live Actions page for current status.

## Immutable action references

- actions/checkout v7.0.1: `3d3c42e5aac5ba805825da76410c181273ba90b1` ([official release](https://github.com/actions/checkout/releases/tag/v7.0.1)).


The immutable references were verified against the official action repositories before publication. The actual hosted run established runner and tool compatibility for this execution; self-hosted runners require their own review.
