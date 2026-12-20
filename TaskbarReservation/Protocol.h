#pragma once
// Window properties used by the taskbar window space reservation.
// They only store layout geometry for the current session and are removed
// automatically when the taskbar window is destroyed.
inline constexpr wchar_t kReservationWidth[] = L"TrafficMonitor.Reservation.Width.v1";
inline constexpr wchar_t kReservationStatusClass[] = L"TrafficMonitor.Reservation.Status.v1";
inline constexpr wchar_t kReservationOwner[] = L"Owner";
inline constexpr wchar_t kReservationLeft[] = L"LeftPx";
inline constexpr wchar_t kReservationRight[] = L"RightPx";
inline constexpr wchar_t kReservationActive[] = L"Active";
