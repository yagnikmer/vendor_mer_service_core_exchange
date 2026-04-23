# MathTest Native Binder Service (AOSP-Style README)

## Overview
This document describes a **production-style Android Native Binder Service** built using:

- AIDL interface (vendor shared contract)
- Native C++ service (vendor / HAL-style daemon)
- init.rc boot integration
- SELinux security policy
- system_server + framework integration

It represents a **real Android vendor service architecture** used in automotive and system-level components.

---

# 📁 1. FINAL FILE STRUCTURE

## 🔵 A. AIDL (SHARED CONTRACT - UNCHANGED)

```
vendor/mer/interfaces/core_exchange/
 ├── aidl/vendor/mer/coreexchange/MathTest.aidl
 ├── Android.bp
```

### ✔ Role
- Defines Binder IPC interface
- Shared between framework + native layers
- No implementation logic

---

## 🟡 B. NATIVE SERVICE (NEW)

```
hardware/mer/coreexchange/
 ├── include/
 │    └── MathTestService.h
 │
 ├── src/
 │    └── MathTestService.cpp
 │
 ├── main.cpp
 │
 ├── math_test_service.rc
 │
 └── Android.bp
```

### ✔ Role
- Runs in `/vendor/bin`
- Registers Binder service in ServiceManager
- Handles IPC requests via AIDL
- Executes actual logic

---

# 🔐 2. SELINUX POLICY (DETAILED)

## 🟣 2.1 NEW FILES

### 📌 (A) math_test.te (NEW)

```te
type math_test_service, domain;
type math_test_service_exec, exec_type, vendor_file_type, file_type;

init_daemon_domain(math_test_service)

binder_use(math_test_service)
binder_call(math_test_service, system_server)
```

### ✔ Purpose
- Defines SELinux domain for native service
- Allows Binder communication

---

### 📌 (B) file_contexts (NEW)

```
/vendor/bin/math_test_service  u:object_r:math_test_service_exec:s0
```

### ✔ Purpose
- Labels native binary for SELinux enforcement

---

### 📌 (C) service_contexts (NEW)

```
math_test   u:object_r:math_test_service:s0
```

### ✔ Purpose
- Maps ServiceManager name → SELinux domain

---

## 🟡 2.2 MODIFIED FILES

### 📌 (A) system_server.te

```te
allow system_server math_test_service:service_manager find;
binder_call(system_server, math_test_service)
```

### ✔ Purpose
- Allows system_server to access native service

---

### 📌 (B) appdomain policy (if required)

```te
binder_call(appdomain, system_server)
```

---

# 🚀 3. BOOT FLOW (CRITICAL)

## 🔄 Execution Sequence

```
1. Kernel boots
2. init process starts
3. init parses rc files:
   /vendor/etc/init/math_test_service.rc
4. service starts:
   /vendor/bin/math_test_service
5. registers with ServiceManager:
   "math_test"
6. Binder thread pool starts
7. system_server starts
8. framework requests service
9. Binder IPC communication happens
```

---

## 📌 IMPORTANT RULE

✔ `.rc` file is NOT manually copied
✔ It is installed automatically by build system into:

```
/vendor/etc/init/math_test_service.rc
```

---

# ⚙️ 4. HOW RC IS INSTALLED

- Controlled by Soong build system
- Because module is marked:

```
vendor: true
```

### Result:

```
hardware/mer/coreexchange/math_test_service.rc
        ↓
/vendor/etc/init/math_test_service.rc
```

---

# 📦 5. BUILD COMMANDS

## 🔹 Step 1: Build AIDL
```
m vendor.mer.coreexchange
```

## 🔹 Step 2: Build native service
```
m math_test_service
```

## 🔹 Step 3: Full build
```
m
```

---

# 📁 6. FINAL OUTPUT ARTIFACTS

## 🟢 Native binary
```
/vendor/bin/math_test_service
```

## 🟢 RC file
```
/vendor/etc/init/math_test_service.rc
```

## 🟢 AIDL outputs
```
vendor.mer.coreexchange-ndk
vendor.mer.coreexchange-java
```

## 🟢 SELinux compiled policies
```
/system/etc/selinux/plat_sepolicy.cil
/vendor/etc/selinux/vendor_sepolicy.cil
```

---

# ⚠️ 7. CRITICAL POINTS

## ❌ 1. RC is NOT manually executed
✔ init handles execution automatically

## ❌ 2. Service name ≠ binary name
```
binary: math_test_service
service: math_test
```

## ❌ 3. SELinux must match all components
- binary label
- service label
- system_server access

## ❌ 4. Binder thread pool is mandatory
Without:
```
startThreadPool()
joinThreadPool()
```
service will fail

## ❌ 5. vendor flag decides partition
```
vendor: true → /vendor partition
```

---

# 🧠 8. FINAL ARCHITECTURE

```
APP
 ↓
Framework Manager
 ↓
system_server
 ↓
Binder IPC
 ↓
Native Service
 ↓
Response
```

---

# 🧾 9. FINAL CORE SUMMARY

## 🔹 What you built
👉 A vendor-native Binder service running in /vendor partition

## 🔹 Components

| Layer | Role |
|------|------|
| AIDL | Interface contract |
| Native service | Execution |
| rc file | Boot trigger |
| init | Launcher |
| SELinux | Security |
| ServiceManager | Registry |

---

## 🔹 Communication flow
```
App → Framework → system_server → Binder → Native service
```

---

## 🔹 Boot mechanism
```
init → rc → start service → register Binder → system_server connects
```

---

## 🔹 Deployment
```
/vendor/bin → executable
/vendor/etc/init → rc file
SELinux → enforcement
```

---

# 🧠 FINAL ONE-LINE TRUTH

👉 Native Binder service is a vendor daemon launched by init.rc, registered in ServiceManager, protected by SELinux, and accessed via AIDL-based Binder IPC from framework or system_server.

