#ifndef TIZEN_H
#define TIZEN_H

#define ENABLE(TIZEN_FEATURE) (defined ENABLE_##TIZEN_FEATURE  && ENABLE_##TIZEN_FEATURE)

#define ENABLE_TIZEN_FIX_PACK_ENTRY 1               /*Kwangtae Ko : Fix the utf-8 encoding problem in pack_entry*/
#define ENABLE_TIZEN_FIX_CONTENT_SNIFFER_PATTERN 1  /*Taesoo Jun : Update the types_table using content-sniffer*/
#define ENABLE_TIZEN_UNLIMITED_PENDING_CONNECTIONS 1  /*Kwangtae Ko : Disable limiting the number of pending connections to enhance the network performance*/
#define ENABLE_TIZEN_USE_CURRENT_SYSTEM_DATETIME 1  /*DongJae KIM : soup-date-is-past checking value, using Current System Year*/
#define ENABLE_TIZEN_FIX_CACHE_DUMP 1 /*Kwangtae Ko : Fix the soup_cache_dump() not to exist a soup.cache2 file when there is no SoupCacheEntry */
#define ENABLE_TIZEN_ON_AUTHENTICATION_REQUESTED 1 /*Sungman Kim : Modify the authentication signal handling method */
#define ENABLE_TIZEN_FIX_PARSING_COOKIE_FOR_HTTPONLY_AND_SECURE 1  /*Raveendra Karu : when logging in to live.com it is redirecting to login page again instead of profile page
				skip_value() interface implemented, used instead of parse_value() for cases "secure" and "httponly" in method parse_one_cookie
				This is done to ensure that the pointer p moves to the beginning of next attribute for that particular cookie. */
#define ENABLE_TIZEN_CHECK_SOCKET_EXISTS_BEFORE_USE_IT 1 /*Kwangtae Ko : error checking about SoupSocket when soup_socket_is_ssl(). */
#define ENABLE_TIZEN_ADD_LOCK_OF_ASYNC_SESSION 1 /*Kwangtae Ko : Add lock of SoupSessionAsync for thread-safe when queue_message() is called from multiple-threads*/

#define ENABLE_TIZEN_REDIRECTION_PREDICTOR 1 /*Kwangtae Ko*/
#define ENABLE_TIZEN_FILTER_INVALID_PROXY_ADDR 1 /*Keunsoon Lee : Filtering invalid proxy address like "0.0.0.0" or "http:///" */

#define ENABLE_TIZEN_ADAPTIVE_HTTP_TIMEOUT 0 /*Raveendra Karu : Implementing adaptive http timed out for dead links. */
#define ENABLE_TIZEN_SOCKET_TIMEDOUT_ERROR  1 /*Raveendra Karu : Added to check the error is because of host unreachable or socket timeout out  */
#define ENABLE_TIZEN_COOKIE_VALIDATION_IN_REDIRECTION_PREDICTION  1 /*Raveendra Karu : Added "Set-Cookie" validation to check whether history entry prediction message "Set-Cookie" value and the redirected message "Set-Cookie" value are equal or not */
#define ENABLE_TIZEN_FIX_RESPONSE_HEADERS_LINEFEED 0 /*Raveendra Karu : Adding Carriage return (\r) and Line feed (\n) for the response headers if server doesnt add */
#define ENABLE_TIZEN_HANDLING_307_REDIRECTION 1 /*Raveendra Karu : Handling redirection (307) of POST, GET responses*/
#define ENABLE_TIZEN_UPDATE_CACHE_ENTRY_CONTENT_TYPE_HEADER 1 /*Raveendra Karu : Update Cache entry's Content-Type header value*/
#define ENABLE_TIZEN_CERTIFICATE_FILE_SET 1 /*Sungman Kim : apply the lazy initialization. The certificate file set is delayed until first https request*/
#define ENABLE_TIZEN_CACHE_FILE_SIZE_VALIDATION 1 /*Praveen : Validate soup cache files on disk for non-zero size when requested*/
#define ENABLE_TIZEN_URI_NORMALIZATION_FOR_QUERY 0 /* Daehyun Yoo : This is about for query part in URI, if the normalization policy is changed. */
#if ENABLE(TIZEN_USE_CURRENT_SYSTEM_DATETIME)
void      soup_date_get_current_system_year     (void);
#endif

#if ENABLE(TIZEN_DLOG)

#ifndef LOG_TAG
#define LOG_TAG "libsoup" /* This LOG_TAG should be defined before including dlog.h. Because dlog.h is using it. */
#endif

#include <dlog.h>

#define TIZEN_LOGD(fmt, args...) LOGD(fmt, ##args)
#define TIZEN_LOGI(fmt, args...) LOGI(fmt, ##args)
#define TIZEN_LOGW(fmt, args...) LOGW(fmt, ##args)
#define TIZEN_LOGE(fmt, args...) LOGE(fmt, ##args)
#define TIZEN_LOGE_IF(cond, fmt, args...) LOGE_IF(cond, fmt, ##args)

#ifdef TIZEN_ENGINEER_MODE

#define TIZEN_SECURE_LOGD(fmt, args...) SECURE_LOGD(fmt, ##args)
#define TIZEN_SECURE_LOGI(fmt, args...) SECURE_LOGI(fmt, ##args)
#define TIZEN_SECURE_LOGW(fmt, args...) SECURE_LOGW(fmt, ##args)
#define TIZEN_SECURE_LOGE(fmt, args...) SECURE_LOGE(fmt, ##args)

#else

#define TIZEN_SECURE_LOGD(fmt, args...)
#define TIZEN_SECURE_LOGI(fmt, args...)
#define TIZEN_SECURE_LOGW(fmt, args...)
#define TIZEN_SECURE_LOGE(fmt, args...)

#endif // TIZEN_ENGINEER_MODE

#else

#define TIZEN_LOGD(fmt, args...)
#define TIZEN_LOGI(fmt, args...)
#define TIZEN_LOGW(fmt, args...)
#define TIZEN_LOGE(fmt, args...)
#define TIZEN_LOGE_IF(cond, fmt, args...)

#define TIZEN_SECURE_LOGD(fmt, args...)
#define TIZEN_SECURE_LOGI(fmt, args...)
#define TIZEN_SECURE_LOGW(fmt, args...)
#define TIZEN_SECURE_LOGE(fmt, args...)

#endif // ENABLE(TIZEN_DLOG)

#endif //#ifndef TIZEN_H


