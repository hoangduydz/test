#pragma once
namespace kgc {
// Starts the worker thread once. Safe to call from the target process only.
void StartWorker();
}  // namespace kgc
