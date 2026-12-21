#include "embedding.h"
#include "debugger.h"
#include "builtins/web/performance.h"
#include "js/Conversions.h"
#ifdef ENABLE_JS_NIGHTMONKEY
#include "runtime/NightRegistration.h"
#endif

namespace builtins::web::console {

class Console : public BuiltinNoConstructor<Console> {
private:
public:
  static constexpr const char *class_name = "Console";
  enum LogType {
    Log,
    Info,
    Debug,
    Warn,
    Error,
  };
  enum Slots { Count };
  static const JSFunctionSpec methods[];
  static const JSPropertySpec properties[];
};

void builtin_impl_console_log(Console::LogType log_ty, const char *msg) {
  if (log_ty == Console::LogType::Log || log_ty == Console::LogType::Info) {
    fprintf(stdout, "%s\n", msg);
    fflush(stdout);
  } else {
    fprintf(stderr, "%s\n", msg);
    fflush(stderr);
  }
}

} // namespace builtins::web::console

namespace {

using componentize::embedding::Runtime;

bool call_then_handler(JSContext *cx, JS::HandleObject receiver,
                       JS::HandleValue extra, JS::CallArgs args) {
  LOG("(call) call then handler");
  Runtime.engine->decr_event_loop_interest();
  return true;
}

bool call_catch_handler(JSContext *cx, JS::HandleObject receiver,
                        JS::HandleValue extra, JS::CallArgs args) {
  LOG("(call) call catch handler");
  Runtime.engine->decr_event_loop_interest();
  Runtime.engine->dump_error(args.get(0), stderr);
  return false;
}

} // namespace

extern "C" {
using componentize::embedding::cabi_free;
using componentize::embedding::ComponentizeRuntime;
using componentize::embedding::CoreVal;
using componentize::embedding::ReportAndClearException;
using componentize::embedding::Runtime;

// These functions are used both internally and also exported for use directly
// by the splicer codegen
// Convert any JavaScript Number (Int32 or double-boxed u32) to its 32-bit
// two's-complement core Wasm i32 bit pattern via JS::ToInt32
// (ECMA-262 ToInt32: https://tc39.es/ecma262/#sec-toint32,
// SpiderMonkey: https://searchfox.org/mozilla-central/source/js/public/Conversions.h).
// Calling handle.toInt32() instead reads raw double storage bits whenever a
// u32 value above INT32_MAX is stored as a SpiderMonkey double.
__attribute__((noinline, export_name("coreabi_from_int32"))) int32_t
from_int32(JS::MutableHandleValue handle) {
  return JS::ToInt32(handle.toNumber());
}

__attribute__((noinline, export_name("coreabi_from_bigint64"))) int64_t
from_bigint64(JS::MutableHandleValue handle) {
  JS::BigInt *arg0 = handle.toBigInt();
  // Try signed s64 before unsigned u64 because a core Wasm i64 carries untyped
  // bits and canonical bindings supply either representation. Checking only
  // BigIntIsUint64 aborts the component on every negative s64 value.
  int64_t arg0_int64;
  if (JS::detail::BigIntIsInt64(arg0, &arg0_int64)) {
    return arg0_int64;
  }
  uint64_t arg0_uint64;
  if (!JS::detail::BigIntIsUint64(arg0, &arg0_uint64)) {
    Runtime.engine->abort(
        "Internal bindgen error in coreabi_from_bigint64 validation");
  }
  return arg0_uint64;
}

__attribute__((noinline, export_name("coreabi_to_bigint64"))) JS::BigInt *
to_bigint64(JSContext *cx, int64_t val) {
  // Signed: s64 lifts pass the BigInt through, u64 lifts apply BigInt.asUintN.
  return JS::detail::BigIntFromInt64(cx, val);
}

/*
 * These 4 "sample" functions are deconstructed after compilation and fully
 * removed. The prime number separates the get from the set in this
 * deconstruction. The generated code is then used to build a template for
 * constructing the generic binding functions from it. By always keeping these
 * samples around we can ensure this approach is resiliant to some degree of
 * compiled output changes, or at least throw a vaguely useful error when that
 * is no longer the case.
 */
__attribute__((export_name("coreabi_sample_i32"))) bool
CoreAbiSampleI32(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  int32_t arg0 = from_int32(args[0]);
  args.rval().setInt32(arg0 * 32771);
  return true;
}

__attribute__((export_name("coreabi_sample_i64"))) bool
CoreAbiSampleI64(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  int64_t arg1 = from_bigint64(args[1]);
  args.rval().setBigInt(to_bigint64(cx, arg1 * 32771));
  return true;
}

__attribute__((export_name("coreabi_sample_f32"))) bool
CoreAbiSampleF32(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  float arg2 = static_cast<float>(args[2].toDouble());
  args.rval().setDouble(arg2 * 32771);
  return true;
}

__attribute__((export_name("coreabi_sample_f64"))) bool
CoreAbiSampleF64(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  double arg3 = args[3].toDouble();
  args.rval().setDouble(arg3 * 32771);
  return true;
}

// Allocation functions for the splicer
__attribute__((optnone, export_name("coreabi_get_import"))) JSFunction *
coreabi_get_import(int32_t idx, int32_t argcnt, const char *name) {
  return JS_NewFunction(Runtime.cx, CoreAbiSampleI32, argcnt, 0, name);
}

__attribute__((export_name("cabi_realloc_adapter"))) void *
cabi_realloc_adapter(void *ptr, size_t orig_size, size_t org_align,
                     size_t new_size) {
  return JS_realloc(Runtime.cx, ptr, orig_size, new_size);
}

// This MUST override the StarlingMonkey core cabi_realloc export
//
// NOTE: You *should* avoid external host calls during realloc
// (ex. using the LOG macro to log a message), as this is a condition
// under which the component may be marked to prevent leaving (doing a new host call).
//
// see: https://github.com/bytecodealliance/wasmtime/blob/aec935f2e746d71934c8a131be15bbbb4392138c/crates/wasmtime/src/runtime/component/func/host.rs#L741
__attribute__((export_name("cabi_realloc"))) void *
cabi_realloc(void *ptr, size_t orig_size, size_t org_align, size_t new_size) {
  // Empty canonical buffers have no backing allocation.
  if (new_size == 0) {
    if (orig_size != 0) {
      JS_free(Runtime.cx, ptr);
    }
    return nullptr;
  }
  if (orig_size == 0) {
    ptr = nullptr;
  }
  void *ret = JS_realloc(Runtime.cx, ptr, orig_size, new_size);
  if (!ret) {
    Runtime.engine->abort("(cabi_realloc) Unable to realloc");
  }
  return ret;
}

__attribute__((export_name("call"))) uint32_t call(uint32_t fn_idx,
                                                   void *argptr) {
  if (Runtime.first_call) {
#ifdef ENABLE_JS_NIGHTMONKEY
    // Enable the AOT-compiled bodies the NightMonkey snapshot transform
    // added, if any; they are not dispatched to before this.
    if (!JS::NightActivate(Runtime.cx)) {
      Runtime.engine->abort("(call) unable to activate NightMonkey");
    }
#endif
    content_debugger::maybe_init_debugger(Runtime.engine, true);
    js::ResetMathRandomSeed(Runtime.cx);
    Runtime.first_call = false;
    if (Runtime.clocks) {
      builtins::web::performance::Performance::timeOrigin.emplace(
          std::chrono::high_resolution_clock::now());
    }
  }
  if (Runtime.cur_fn_idx != -1) {
    Runtime.engine->abort("(call) unexpected call state, post_call was not called after last call");
  }
  Runtime.cur_fn_idx = fn_idx;
  if (argptr) {
    Runtime.free_list.push_back(argptr);
  }
  ComponentizeRuntime::CoreFn *fn = &Runtime.fns[fn_idx];
  if (Runtime.debug) {
    fprintf(stderr, "(call) Function [%d] - ", fn_idx);
    fprintf(stderr, "(");
    if (fn->paramptr) {
      fprintf(stderr, "*");
    }
    bool first = true;
    for (int i = 0; i < fn->args.size(); i++) {
      if (first) {
        first = false;
      } else {
        fprintf(stderr, ", ");
      }
      fprintf(stderr, "%s", core_ty_str(fn->args[i]));
    }
    fprintf(stderr, ")");
    if (fn->ret.has_value()) {
      fprintf(stderr, " -> ");
      if (fn->retptr) {
        fprintf(stderr, "*");
      }
      fprintf(stderr, "%s", core_ty_str(fn->ret.value()));
    }
    fprintf(stderr, "\n");
  }

  JSAutoRealm ar(Runtime.cx, Runtime.engine->global());

  JS::RootedVector<JS::Value> args(Runtime.cx);
  if (!args.resize(fn->args.size() + (fn->retptr ? 1 : 0))) {
    Runtime.engine->abort("(call) unable to allocate memory for array resize");
  }

  LOG("(call) setting args");
  int argcnt = 0;
  if (fn->paramptr) {
    args[0].setInt32((uint32_t)argptr);
    argcnt = 1;
  } else if (fn->args.size() > 0) {
    // argptr is only null for zero-param exports (see the free_list push
    // above); fail fast rather than read a null buffer.
    MOZ_RELEASE_ASSERT(argptr);
    uint32_t *curptr = static_cast<uint32_t *>(argptr);
    argcnt = fn->args.size();
    for (int i = 0; i < argcnt; i++) {
      switch (fn->args[i]) {
      case CoreVal::I32:
        args[i].setInt32(*curptr);
        curptr += 1;
        break;
      case CoreVal::I64:
        args[i].setBigInt(to_bigint64(Runtime.cx, *(int64_t *)(curptr)));
        curptr += 2;
        break;
      case CoreVal::F32:
        args[i].setNumber(*((float *)curptr));
        curptr += 1;
        break;
      case CoreVal::F64:
        args[i].setNumber(*((double *)curptr));
        curptr += 2;
        break;
      }
    }
  }

  void *retptr = nullptr;
  if (fn->retptr) {
    LOG("(call) setting retptr at arg %d\n", argcnt);
    retptr = cabi_realloc(nullptr, 0, 4, fn->retsize);
    Runtime.free_list.push_back(retptr);
    args[argcnt].setInt32((uint32_t)retptr);
  }

  LOG("(call) JS lowering call");
  Runtime.engine->incr_event_loop_interest();
  JS::RootedValue r(Runtime.cx);
  if (!JS_CallFunctionValue(Runtime.cx, nullptr, fn->func, args, &r)) {
    LOG("(call) runtime JS Error");
    ReportAndClearException(Runtime.cx);
    abort();
  }

  // all calls are async functions returning promises
  LOG("(call) getting promise return");
  JS::RootedObject promise(Runtime.cx, &r.toObject());
  if (!promise) {
    // caught Result<> errors won't bubble here, so these are just critical
    // errors (same for promise rejections)
    Runtime.engine->abort("(call) unable to obtain call promise");
  }

  RootedObject empty_receiver(Runtime.cx, JS_NewPlainObject(Runtime.cx));
  JS::RootedObject call_then_handler_obj(
      Runtime.cx,
      create_internal_method<call_then_handler>(Runtime.cx, empty_receiver));
  JS::RootedObject call_catch_handler_obj(
      Runtime.cx,
      create_internal_method<call_catch_handler>(Runtime.cx, empty_receiver));
  if (!call_then_handler_obj || !call_catch_handler_obj) {
    Runtime.engine->abort("(call) unable to obtain call promise");
  }

  LOG("(call) adding promise reactions");
  if (!JS::AddPromiseReactions(Runtime.cx, promise, call_then_handler_obj,
                               call_catch_handler_obj)) {
    LOG("(call) unable to add promise reactions");
    ReportAndClearException(Runtime.cx);
    abort();
  }

  LOG("(call) driving event loop to promise completion");
  if (!Runtime.engine->run_event_loop()) {
    Runtime.engine->abort("(call) event loop error");
  }

  LOG("(call) retrieving promise result");
  auto promise_state = JS::GetPromiseState(promise);
  if (promise_state != JS::PromiseState::Fulfilled) {
    if (promise_state == JS::PromiseState::Pending) {
      LOG("(call) Unexpected promise state pending");
    } else {
      LOG("(call) Unexpected promise state rejected");
    }
    abort();
  }

  RootedValue ret(Runtime.cx, JS::GetPromiseResult(promise));

  // Handle singular returns
  if (!fn->retptr && fn->ret.has_value()) {
    LOG("(call) singular return");
    retptr = cabi_realloc(0, 0, 4, fn->retsize);
    Runtime.free_list.push_back(retptr);
    switch (fn->ret.value()) {
    case CoreVal::I32:
      *((uint32_t *)retptr) = from_int32(&ret);
      break;
    case CoreVal::I64:
      *((int64_t *)retptr) = from_bigint64(&ret);
      break;
    case CoreVal::F32:
      *((float *)retptr) = ret.isInt32() ? static_cast<float>(ret.toInt32())
                                         : static_cast<float>(ret.toDouble());
      break;
    case CoreVal::F64:
      *((double *)retptr) =
          ret.isInt32() ? static_cast<double>(ret.toInt32()) : ret.toDouble();
      break;
    }
  }

  LOG("(call) end");

  // we always return a retptr (even if null)
  // the wrapper will drop it if not needed
  return (uint32_t)retptr;
}

__attribute__((export_name("post_call"))) void post_call(uint32_t fn_idx) {
  LOG("(post_call) Function [%d]", fn_idx);
  if (Runtime.cur_fn_idx != fn_idx) {
    LOG("(post_call) Unexpected call state, post_call must only be called "
        "immediately after call");
    abort();
  }
  Runtime.cur_fn_idx = -1;
  for (void *ptr : Runtime.free_list) {
    cabi_free(ptr);
  }
  Runtime.free_list.clear();
  RootedValue result(Runtime.cx);
  LOG("(post_call) end");
}

__attribute__((export_name("check_init"))) ComponentizeRuntime::InitError
check_init() {
  JSAutoRealm ar(Runtime.cx, Runtime.engine->global());
  JS::RootedValue exc(Runtime.cx);
  if (JS_GetPendingException(Runtime.cx, &exc)) {
    ReportAndClearException(Runtime.cx);
  }
  if (!Runtime.missing_env.empty()) {
    fprintf(stderr, "Missing required environment variable %s\n",
            Runtime.missing_env.c_str());
  }
  return Runtime.init_err;
}

// getenv() for a variable componentize.js always sets. Records the name when
// it is missing so check_init() can report it.
static const char *required_env(const char *name) {
  const char *value = getenv(name);
  if (!value) {
    Runtime.missing_env = name;
  }
  return value;
}

__attribute__((export_name("componentize.wizer"))) void
componentize_initialize() {
  // getenv() returns nullptr when unset, and atoi(nullptr) is UB.
  // Default omitted optional flags to disabled.
  const char *is_debug = getenv("DEBUG");
  if (is_debug && atoi(is_debug)) {
    Runtime.debug = true;
  }

  const char *feature_clocks = getenv("FEATURE_CLOCKS");
  if (feature_clocks && atoi(feature_clocks)) {
    Runtime.clocks = true;
  }

  __wizer_initialize();
  char env_name[100];
  LOG("(wizer) retrieve and generate the export bindings");
  RootedValue nsVal(Runtime.cx, Runtime.engine->script_value());
  RootedObject ns(Runtime.cx, &nsVal.toObject());
  RootedObject initializer_global(Runtime.cx, Runtime.engine->init_script_global());
  if (!JS_SetProperty(Runtime.cx, initializer_global, "$source_mod", nsVal)) {
    Runtime.init_err = ComponentizeRuntime::InitError::FnList;
    return;
  }
  RootedString source_name(Runtime.cx, JS_NewStringCopyZ(Runtime.cx, Runtime.source_name.c_str()));
  MOZ_RELEASE_ASSERT(source_name);
  RootedValue source_name_val(Runtime.cx, StringValue(source_name));
  HandleValueArray args(source_name_val);
  RootedValue rval(Runtime.cx);
  if (!JS_CallFunctionName(Runtime.cx, initializer_global, "bindExports", args, &rval)) {
    Runtime.init_err = ComponentizeRuntime::InitError::FnList;
    return;
  }

  // Guard required Wizer export env vars: getenv() returns nullptr when missing,
  // which would cause UB in atoi()/JS_GetProperty() or a null dereference on arg_tys[0].
  const char *export_count = required_env("EXPORT_CNT");
  if (!export_count) {
    Runtime.init_err = ComponentizeRuntime::InitError::FnList;
    return;
  }
  uint32_t export_cnt = atoi(export_count);
  for (size_t i = 0; i < export_cnt; i++) {
    ComponentizeRuntime::CoreFn *fn = &Runtime.fns.emplace_back();

    sprintf(&env_name[0], "EXPORT%zu_NAME", i);
    const char *name = required_env(env_name);
    if (!name) {
      Runtime.init_err = ComponentizeRuntime::InitError::FnList;
      return;
    }
    LOG("(wizer) export binding for %s", name);
    RootedValue function_binding(Runtime.cx);
    if (!JS_GetProperty(Runtime.cx, initializer_global, name, &function_binding)) {
      Runtime.init_err = ComponentizeRuntime::InitError::FnList;
      return;
    }

    fn->func.init(Runtime.cx, function_binding);

    // rudimentary data marshalling to parse the core ABI
    // export type from the env vars
    sprintf(&env_name[0], "EXPORT%zu_ARGS", i);
    const char *arg_tys = required_env(env_name);
    if (!arg_tys) {
      Runtime.init_err = ComponentizeRuntime::InitError::TypeParse;
      return;
    }
    int j = 0;
    char ch;
    if (arg_tys[0] == '*') {
      fn->paramptr = true;
      j++;
    }
    while (true) {
      ch = arg_tys[j];
      if (ch == '\0')
        break;
      if (strncmp(&arg_tys[j], "i32", 3) == 0) {
        fn->args.push_back(CoreVal::I32);
        j += 3;
      } else if (strncmp(&arg_tys[j], "i64", 3) == 0) {
        fn->args.push_back(CoreVal::I64);
        j += 3;
      } else if (strncmp(&arg_tys[j], "f32", 3) == 0) {
        fn->args.push_back(CoreVal::F32);
        j += 3;
      } else if (strncmp(&arg_tys[j], "f64", 3) == 0) {
        fn->args.push_back(CoreVal::F64);
        j += 3;
      } else {
        Runtime.init_err = ComponentizeRuntime::InitError::TypeParse;
        return;
      }
      if (arg_tys[j] == ',') {
        j++;
      }
    }

    sprintf(&env_name[0], "EXPORT%zu_RET", i);
    arg_tys = required_env(env_name);
    if (!arg_tys) {
      Runtime.init_err = ComponentizeRuntime::InitError::TypeParse;
      return;
    }
    j = 0;
    if (arg_tys[0] != '\0') {
      if (arg_tys[0] == '*') {
        fn->retptr = true;
        j++;
      }
      if (strncmp(&arg_tys[j], "i32", 3) == 0) {
        fn->ret.emplace(CoreVal::I32);
      } else if (strncmp(&arg_tys[j], "i64", 3) == 0) {
        fn->ret.emplace(CoreVal::I64);
      } else if (strncmp(&arg_tys[j], "f32", 3) == 0) {
        fn->ret.emplace(CoreVal::F32);
      } else if (strncmp(&arg_tys[j], "f64", 3) == 0) {
        fn->ret.emplace(CoreVal::F64);
      } else {
        Runtime.init_err = ComponentizeRuntime::InitError::TypeParse;
        return;
      }
    }

    sprintf(&env_name[0], "EXPORT%zu_RETSIZE", i);
    const char *retsize = required_env(env_name);
    if (!retsize) {
      Runtime.init_err = ComponentizeRuntime::InitError::TypeParse;
      return;
    }
    fn->retsize = atoi(retsize);
  }
}
}

namespace componentize::embedding {
static bool ReallocFn(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  void *old_ptr = (void *)args[0].toInt32();
  size_t old_len = args[1].toInt32();
  size_t align = args[2].toInt32();
  size_t new_len = args[3].toInt32();
  // This wrapper is only used by generated lowering code. Native JS values
  // can retain allocations made through the general cabi_realloc export.
  if (old_ptr) {
    Runtime.free_list_remove(old_ptr);
  }
  void *ptr = cabi_realloc(old_ptr, old_len, align, new_len);
  if (ptr) {
    Runtime.free_list.push_back(ptr);
  }
  args.rval().setInt32((uint32_t)ptr);
  return true;
}

static bool DeallocFn(JSContext *cx, unsigned argc, JS::Value *vp) {
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  uint32_t ptr;
  if (!JS::ToUint32(cx, args[0], &ptr)) {
    return false;
  }
  Runtime.free_list_remove((void *)ptr);
  cabi_free((void *)ptr);
  args.rval().setUndefined();
  return true;
}

void cabi_free(void *ptr) {
  LOG("(cabi_free) %d", (uint32_t)ptr);
  JS_free(Runtime.cx, ptr);
}

const char *core_ty_str(CoreVal ty) {
  switch (ty) {
  case CoreVal::I32:
    return "i32";
  case CoreVal::I64:
    return "i64";
  case CoreVal::F32:
    return "f32";
  case CoreVal::F64:
    return "f64";
  }
}

// Note requires an AutoRealm
bool ReportAndClearException(JSContext *cx) {
  JS::ExceptionStack stack(cx);
  if (!JS::StealPendingExceptionStack(cx, &stack)) {
    LOG("(err) Uncatchable exception thrown");
    return false;
  }

  JS::ErrorReportBuilder report(cx);
  if (!report.init(cx, stack, JS::ErrorReportBuilder::WithSideEffects)) {
    LOG("(err) Couldn't build error report");
    return false;
  }

  JS::PrintError(stderr, report, false);
  return true;
}

void *LAST_SBRK = nullptr;
JS::PersistentRootedObject AB;
static bool GetMemBuffer(JSContext *cx, unsigned argc, JS::Value *vp) {
  if (sbrk(0) != LAST_SBRK) {
    LAST_SBRK = sbrk(0);
#ifdef DEBUG
    void *base = (void *)64;
#else
    void *base = 0;
#endif
    JS::RootedObject mem_buffer(cx, JS::NewArrayBufferWithUserOwnedContents(
                                        cx, (size_t)LAST_SBRK, base));
    AB.set(mem_buffer);
  }
  JS::CallArgs args = JS::CallArgsFromVp(argc, vp);
  args.rval().setObject(*AB);
  return true;
}

bool install(api::Engine *engine) {
  Runtime.engine = engine;
  Runtime.cx = engine->cx();
  AB.init(engine->cx());

  char env_name[100];

  // SOURCE_NAME and IMPORT_CNT are unset when StarlingMonkey's weval IC cache
  // build initializes the embedding without componentize.js, so default them
  // rather than pass nullptr to std::string or atoi.
  const char *source_name = getenv("SOURCE_NAME");
  Runtime.source_name = source_name ? source_name : "";

  // -- Wire up the imports  --
  const char *import_count = getenv("IMPORT_CNT");
  uint32_t import_cnt = import_count ? atoi(import_count) : 0;

  JS::RootedObject import_bindings(
      Runtime.cx, JS::NewArrayObject(Runtime.cx, 3 + import_cnt));

  LOG("(wizer) create the memory buffer JS object");
  JS::RootedObject mem(Runtime.cx, JS_NewPlainObject(Runtime.cx));
  if (!JS_DefineProperty(Runtime.cx, mem, "buffer", GetMemBuffer, nullptr,
                         JSPROP_ENUMERATE)) {
    return false;
  }

  JS_SetElement(Runtime.cx, import_bindings, 0, mem);

  LOG("(wizer) create the realloc JS function");
  JSFunction *realloc_fn =
      JS_NewFunction(Runtime.cx, ReallocFn, 0, 0, "realloc");
  if (!realloc_fn) {
    return false;
  }
  JS::RootedObject function_obj(Runtime.cx, JS_GetFunctionObject(realloc_fn));
  JS_SetElement(Runtime.cx, import_bindings, 1, function_obj);

  JSFunction *dealloc_fn = JS_NewFunction(Runtime.cx, DeallocFn, 0, 0, "dealloc");
  if (!dealloc_fn) {
    return false;
  }
  function_obj = JS_GetFunctionObject(dealloc_fn);
  if (!JS_SetElement(Runtime.cx, import_bindings, 2, function_obj)) {
    return false;
  }

  LOG("(wizer) create the %d import JS functions", import_cnt);
  for (size_t i = 0; i < import_cnt; i++) {
    sprintf(&env_name[0], "IMPORT%zu_NAME", i);
    const char *name = getenv(env_name);
    if (!name) {
      fprintf(stderr, "Missing required environment variable %s\n", env_name);
      return false;
    }
    sprintf(&env_name[0], "IMPORT%zu_ARGCNT", i);
    const char *arg_count = getenv(env_name);
    if (!arg_count) {
      fprintf(stderr, "Missing required environment variable %s\n", env_name);
      return false;
    }
    uint32_t argcnt = atoi(arg_count);

    JSFunction *import_fn = coreabi_get_import(i, argcnt, name);
    if (!import_fn) {
      return false;
    }
    JS::RootedObject function_obj(Runtime.cx, JS_GetFunctionObject(import_fn));
    JS_SetElement(Runtime.cx, import_bindings, 3 + i, function_obj);
  }

  LOG("(wizer) setting the binding global");
  if (!JS_DefineProperty(engine->cx(), engine->init_script_global(), "$bindings",
                         import_bindings, 0)) {
    return false;
  }

  LOG("(wizer) complete");

  return true;
}

} // namespace componentize::embedding
