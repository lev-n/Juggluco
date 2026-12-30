/*      This file is part of Juggluco, an Android app to receive and display         */
/*      glucose values from Freestyle Libre 2 and 3 sensors.                         */
/*                                                                                   */
/*      Juggluco is free software: you can redistribute it and/or modify             */
/*      it under the terms of the GNU General Public License as published            */
/*      by the Free Software Foundation, either version 3 of the License, or         */
/*      (at your option) any later version.                                          */
/*                                                                                   */
/*      Juggluco is distributed in the hope that it will be useful, but              */
/*      WITHOUT ANY WARRANTY; without even the implied warranty of                   */
/*      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                         */
/*      See the GNU General Public License for more details.                         */
/*                                                                                   */
/*      You should have received a copy of the GNU General Public License            */
/*      along with Juggluco. If not, see <https://www.gnu.org/licenses/>.            */

// Counts how often the sender thread of a mirror does not end when the mirror is changed to receiving only (#533).
// Compiles the unchanged datbackup.cpp and datbackup.hpp. The stand-ins below replace the rest of libg.so.
// The change is made at the moment the sender thread logs "doend: ... continue", so the order is the same every time.
// Run it with ./run.sh
#include <functional>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <unistd.h>
#ifdef __APPLE__
static pid_t gettid() { return 1; }
#endif
#include "datbackup.cpp"

// ---- stand-ins: what the rest of libg.so gives datbackup.cpp. No network, no sensor. -------------------------------
Settings *settings = nullptr;
Sensoren *sensors = nullptr;
std::string_view globalbasedir;
std::vector<Numdata *> numdatas;
std::mutex caliMutex;
std::atomic_bool wearmessages[maxallhosts];
time_t oldTwilioTimes = 0;
int Sensoren::deletedit = 0;
SensorGlucoseData *Sensoren::isdeleted = nullptr;
pid_t getTid() { return 1; }
void backupbase(std::string_view) {}
void showbackup() {}
bool rmInitLayout() { return false; }
void stopreceiver() {}
void startreceiver(const char *, passhost_t *, int &) {}
bool receiveractive(bool) { return true; }
void startReceiverThread(int) {}
void receivetimeout(int, int) {}
void sendtimeout(int, int) {}
void receiversockopt(int) {}
void clearnetworkcache() {}
bool getaddr(const char *, const char *, struct sockaddr_in6 *) { return true; }
int messagemakeconnection(passhost_t *, int &, crypt_t *, char) { return -1; }
int updatenums(crypt_t *, Connect *, struct changednums *, int) { return 1; }
bool numsbackupsendinit(crypt_t *, Connect *, struct changednums *, uint32_t) { return true; }
int writeStartime(crypt_t *, Connect *, const int) { return 1; }
const CaliPara *getCaliBefore(const CaliPara *f, const CaliPara *, uint32_t) { return f; }
int TCPConnect::makeconnection2withoptions(passhost_t *, char, bool, int) { return -1; }
int SensorGlucoseData::updatescan(crypt_t *, Connect *, int, int, bool, int) { return 1; }
int SensorGlucoseData::newsendhistory(crypt_t *, Connect *, int, int, bool, int) { return 1; }
int SensorGlucoseData::oldsendhistory(crypt_t *, Connect *, int, int, bool, int) { return 1; }
void SensorGlucoseData::prunedata() {}
bool Connect::sendbackup(crypt_t *) { return true; }
bool Connect::sendrender(crypt_t *, uint16_t) { return true; }
int Connect::shakehands(passhost_t *, char) { return -1; }
bool Connect::receivepassinit(passhost_t *, crypt_t *) { return true; }
bool Connect::sendcommand(crypt_t *, const unsigned char *, int) { return true; }
bool Connect::noacksendone(crypt_t *, const uint32_t) { return true; }
bool Connect::sendBlueWatch(crypt_t *, int8_t, int8_t) { return true; }
int Connect::makeconnection(passhost_t *, crypt_t *, char) { return -1; }
bool Connect::sendResetDevices(crypt_t *) { return true; }
bool Connect::sendwakeupstream(crypt_t *) { return true; }
bool Connect::activegetcommands(passhost_t *, crypt_t *) { return false; }
dataonlyptr Connect::receivedataonly_s(crypt_t *, const int) { return {}; }
bool Connect::s_noacksendcommand(crypt_t *, const unsigned char *, int) { return true; }
bool Connect::senddata(crypt_t *, const std::vector<subdata> &, std::string_view, uint16_t, const uint8_t *, int) { return true; }
bool Connect::senddata(crypt_t *, const int, const senddata_t *, const int, std::string_view, uint16_t, const uint8_t *, int) { return true; }
// ICE is not used; its class is compiled with datbackup.cpp
int hostselect(std::string_view) { return 0; }
juice_agent *createAgent(int) { return nullptr; }
bool initAgent(juice_agent *, int) { return false; }
void recreateAgents() {}
void ICE_data::setshutdown() {}
void ICEConnect::clearCandidates() {}
void ICEConnect::handleCandidates() {}
int ICE_data::receive(juice_agent_t *, char *, const int) { return -1; }
int ICE_data::senddata(juice_agent_t *, const char *, int) { return -1; }
void ICE_data::shutDown(juice_agent_t *) {}
void ICE_data::end(juice_agent_t *) {}
extern "C" void ascon_aead_cleanup(ascon_aead_ctx_t *) {}
extern "C" void resetAgent(juice_agent_t *) {}
extern "C" void juice_destroy(juice_agent_t *) {}
extern "C" juice_state_t juice_get_state(juice_agent_t *) { return {}; }
extern "C" void juice_set_log_level(juice_log_level_t) {}

static void change(bool send) {
    if (backup->changehost(0, nullptr, nullptr, 0, true, "9996", false, send, false, false, true, false, "", 1, false, "test", false, true) != 0) { puts("changehost failed"); _exit(2); }
}
// All log lines of datbackup.* come here.
static std::atomic_bool armed, changed;
extern "C" int logprint(const char *fmt, ...) {
    if (strstr(fmt, "doend: con_vars=%p continue") && armed.exchange(false)) {
        std::thread(change, false).join();          // another thread changes the mirror to receiving only
        changed = true;
    }
    return 0;
}
extern "C" void LOGGERN(const char *, int) {}
extern "C" void flerror(const char *, ...) {}

template <class F> static bool within5s(F f) {
    for (int i = 0; i < 5000; i++) { if (f()) return true; usleep(1000); }
    return f();
}
static bool hasthread() { return std::atomic_ref(backup->con_vars[0]).load(); }
static bool waits() { return std::atomic_ref(mirrorstatus[0].sender.locked).load(); }
static void need(bool ok, const char *what) { if (!ok) { printf("test does not work: %s\n", what); _exit(2); } }

int main(int argc, char **argv) {
    const int turns = argc > 1 ? atoi(argv[1]) : 20;
    char dir[] = "/tmp/mirrorendXXXXXX";
    globalbasedir = mkdtemp(dir);
    sensors = new Sensoren(globalbasedir);
    Backup::startbackup(globalbasedir);
    change(false);
    networkpresent = true;
    int lost = 0;
    for (int i = 0; i < turns; i++) {
        change(true);                               // starts the sender thread
        need(within5s([] { return hasthread() && waits(); }), "sender thread did not start");
        usleep(20000);
        changed = false;
        armed = true;
        backup->getupdatedata()->wakesender();      // as after a new value
        need(within5s([] { return changed.load(); }), "no log line of doend()");
        for (int ms = 0; ms < 500 && hasthread(); ms++) usleep(1000);
        if (hasthread()) lost++;
    }
    printf("sender thread did not end: %d of %d\n", lost, turns);
    fflush(stdout);
    std::filesystem::remove_all(dir);
    _exit(lost != 0);
}
