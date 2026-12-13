/* Copyright 2026 teamprof.net@gmail.com
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this
 * software and associated documentation files (the "Software"), to deal in the Software
 * without restriction, including without limitation the rights to use, copy, modify,
 * merge, publish, distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to the following
 * conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
 * PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
 * OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
/*
For ESP32/ESP32C3/ESP32S3, please use the following settings in Arduino IDE:
- On Arduino IDE, click menu "Tools" -> "Board: " -> "Board Manager..." -> 
    "DFRobot FireBeetle 2 ESP32-C6" or
    "XIAO_ESP32C3" or
    "XIAO_ESP32S3" or
    "XIAO_ESP32C5" or
    "XIAO_ESP32C6"
- On Arduino IDE, click menu "Tools" -> "USB CDC On Boot:" -> "Enable"
*/
#include <Arduino.h>

#include "./src/ArduProfApp.h"
#include "./src/AppContext.h"
#include "./src/thread/QueueMain.h"
#include "./src/thread/TaskProfiler.h"
#include "./src/util/chip_info.h"

#include "./src/AppLog.h"
static const char *TAG = "main";

///////////////////////////////////////////////////////////////////////////////
static void initGlobalVar(void)
{
}

static void startTasks(void)
{
    auto &ctx = getAppContext();
    if (ctx.queueMain)
    {
        static_cast<QueueMain *>(ctx.queueMain)->start(&ctx);
    } else {
        APP_LOGD(TAG, "%s: ctx.queueMain is NULL", __func__);
    }

    if (ctx.threadApp)
    {
        ctx.threadApp->start(&ctx);
    } else {
        APP_LOGD(TAG, "%s: ctx.threadApp is NULL", __func__);
    }

    if (ctx.threadGui)
    {
        ctx.threadGui->start(&ctx);
    } else {
        APP_LOGD(TAG, "%s: ctx.threadGui is NULL", __func__);
    }

    if (ctx.threadButton) 
    {
        ctx.threadButton->start(&ctx);
    } 
    else 
    {
        APP_LOGD(TAG, "%s: ctx.threadButton is NULL", __func__);
    }

    TaskProfiler::start();
}

// set debug port to USB/CDC if USB/CDC is found without INIT_DEBUG_PORT_TIMEOUT
// otherwise, set debug port to Serial0 (UART0)
#define INIT_DEBUG_PORT_TIMEOUT 3000 // in unit of ms
static void initDebugPort(void)
{
    // Serial.setDebugOutput(false);
    Serial.begin(115200);

    bool isCDC = (bool)(Serial);
    int timeout = 0;
    while (!isCDC && timeout < INIT_DEBUG_PORT_TIMEOUT)
    {
        delay(100);
        timeout += 100;
        isCDC = (bool)(Serial);
    }
    delay(500);

    /////////////////////////////////////////////////////////////////////////////
    wl_log_init();
    /////////////////////////////////////////////////////////////////////////////

    if (isCDC)
    {
        APP_LOGD(TAG, "%s: set debug port to USB/CDC", __func__);
    }
    else
    {
        Serial1.begin(115200);
        APP_LOGD(TAG, "%s: set debug port to UART0", __func__);
    }
}

///////////////////////////////////////////////////////////////////////////////
void setup()
{
    initDebugPort();

    chip::printInfo();

    initGlobalVar();
    startTasks();
}

void loop()
{
    auto& ctx = getAppContext();
    auto qMain = static_cast<QueueMain *>(ctx.queueMain);
    assert(qMain);
    qMain->messageLoop(0); // non-blocking
    // qMain->messageLoop();  // blocking until event received and proceed
    // qMain->messageLoopForever(); // never return
    delay(100); // delay 0.1s

    // static int count = 0;
    // APP_LOGD(TAG("count=%d", count++);
    // delay(1000);    // delay 1s
}
