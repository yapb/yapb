//
// YaPB, started from PODBot by Count Floyd
// Maintained by YaPB Team <yapb@jeefo.net>
//
// SPDX-License-Identifier: Unlicense
//

#pragma once

namespace bot {

// thin transport wrapper: browser plugins use the host bridge, desktop uses ystl::http
class Http final : public ystl::Singleton<Http> {
private:
  IMetaWasmBridge *bridge_ {};
  HttpClientResult status_ { HttpClientResult::Undefined };

public:
  Http () = default;
  ~Http () = default;

public:
  // attach a host-provided wasm bridge, version checked before use
  void SetBridge (IMetaWasmBridge *bridge);

  bool HasBridge () const {
    return bridge_ != nullptr;
  }

  bool HasTlsSupport () const;
  bool HasCaBundle () const;

  void SetUserAgent (ystl::StringRef ua);
  bool SetCaFile (ystl::StringRef path);

  void Startup (ystl::StringRef host_check, ystl::StringRef error_if_down = "", int32_t timeout = 5);

  bool DownloadFile (ystl::StringRef url, ystl::StringRef local_path, int32_t timeout = 5);
  bool UploadFile (ystl::StringRef url, ystl::StringRef local_path, int32_t timeout = 5);

  HttpClientResult GetLastStatusCode () const {
    return status_;
  }

  // browser-local persistence for virtual filesystem files (no-op on desktop)
  bool SavePersistentFile (ystl::StringRef path);
  bool LoadPersistentFile (ystl::StringRef path);
  bool DeletePersistentFile (ystl::StringRef path);
};

// expose global
YSTL_EXPOSE_GLOBAL_SINGLETON (Http, http);

} // namespace bot
