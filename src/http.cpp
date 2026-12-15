//
// YaPB, started from PODBot by Count Floyd
// Maintained by YaPB Team <yapb@jeefo.net>
//
// SPDX-License-Identifier: Unlicense
//

#include <yapb.h>

namespace bot {

void Http::SetBridge (IMetaWasmBridge *bridge) {
  if (!bridge) {
    bridge_ = nullptr;
    return;
  }
  const int version = bridge->GetApiVersion ();

  // major pins the vtable layout, minor only grows the tail
  if (IMetaWasmBridge::ApiMajor (version) != kMetaWasmBridgeApiMajor ||
      IMetaWasmBridge::ApiMinor (version) < kMetaWasmBridgeApiMinor) {
    bridge_ = nullptr;
    return;
  }
  bridge_ = bridge;
}

bool Http::HasTlsSupport () const {
  if (bridge_) {
    return bridge_->HasTlsSupport ();
  }
  return ystl::http.has_tls_support ();
}

bool Http::HasCaBundle () const {
  if (bridge_) {
    return true;
  }
  return ystl::http.has_ca_bundle ();
}

void Http::SetUserAgent (ystl::StringRef ua) {
  if (!bridge_) {
    ystl::http.set_user_agent (ua);
  }
}

bool Http::SetCaFile (ystl::StringRef path) {
  if (bridge_) {
    return true;
  }
  return ystl::http.set_ca_file (path);
}

void Http::Startup (ystl::StringRef host_check, ystl::StringRef error_if_down, int32_t timeout) {
  if (!bridge_) {
    ystl::http.startup (host_check, error_if_down, static_cast<uint32_t> (timeout));
  }
}

bool Http::DownloadFile (ystl::StringRef url, ystl::StringRef local_path, int32_t timeout) {
  if (bridge_) {
    const bool ok = bridge_->DownloadFile (url.chars (), local_path.chars ());

    status_ = static_cast<HttpClientResult> (bridge_->GetLastHttpStatus ());
    if (ok) {
      bridge_->SavePersistentFile (local_path.chars ());
    }
    return ok;
  }
  const bool ok = ystl::http.download_file (url, local_path, timeout);

  status_ = ystl::http.get_last_status_code ();
  return ok;
}

bool Http::UploadFile (ystl::StringRef url, ystl::StringRef local_path, int32_t timeout) {
  if (bridge_) {
    const bool ok = bridge_->UploadFile (url.chars (), local_path.chars ());

    status_ = static_cast<HttpClientResult> (bridge_->GetLastHttpStatus ());
    return ok;
  }
  const bool ok = ystl::http.upload_file (url, local_path, timeout);

  status_ = ystl::http.get_last_status_code ();
  return ok;
}

bool Http::SavePersistentFile (ystl::StringRef path) {
  return bridge_ && bridge_->SavePersistentFile (path.chars ());
}

bool Http::LoadPersistentFile (ystl::StringRef path) {
  return bridge_ && bridge_->LoadPersistentFile (path.chars ());
}

bool Http::DeletePersistentFile (ystl::StringRef path) {
  return bridge_ && bridge_->DeletePersistentFile (path.chars ());
}

} // namespace bot
