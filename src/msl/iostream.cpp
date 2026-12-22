#ifdef VERSION_JP
#line 2 "J:\\CW-2.7\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Src\\iostream.cpp"
#else
#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Src\\iostream.cpp"
#endif
#include "ios"
#include "stdio.h"
#include "istream"
#include "ostream"
#include "fstream"
#include "memory"
#include "new"

namespace std {

int ios_base::index_;
int __nInit::ninit_cnt_s;
int __wInit::winit_cnt_s;

// CodeWarrior delegates stream construction and destruction to __nInit and __wInit.
#ifdef __MWERKS__
#pragma suppress_init_code on
#endif
istream cin;
ostream cout;
ostream clog;
ostream cerr;
wistream wcin;
wostream wcout;
wostream wclog;
wostream wcerr;
#ifdef __MWERKS__
#pragma suppress_init_code off
#endif

__nInit::__nInit()
{
    static filebuf fin(stdin);
    static filebuf fout(stdout);
    static filebuf ferr(stderr);
    if (ninit_cnt_s++ == 0) {
        new (&cin) istream(&fin);
        new (&cout) ostream(&fout);
        new (&cerr) ostream(&ferr);
        new (&clog) ostream(&ferr);
        cin.tie(&cout);
        cerr.tie(&cout);
        cerr.setf(ios_base::unitbuf);
        clog.tie(&cout);
        fin.pubsetbuf(0, 0);
        fout.pubsetbuf(0, 0);
        ferr.pubsetbuf(0, 0);
    }
}

__nInit::~__nInit()
{
    // GCC registers destructors for the global streams at exit.
    if (--ninit_cnt_s == 0)
    {
        cout.flush();
        cerr.flush();
        clog.flush();
#ifdef __MWERKS__
        __destroy(&cin);
        __destroy(&cout);
        __destroy(&cerr);
        __destroy(&clog);
#endif
    }
}

__wInit::__wInit()
{
    static wfilebuf wfin(stdin);
    static wfilebuf wfout(stdout);
    static wfilebuf wferr(stderr);
    if (winit_cnt_s++ == 0) {
        new (&wcin) wistream(&wfin);
        new (&wcout) wostream(&wfout);
        new (&wcerr) wostream(&wferr);
        new (&wclog) wostream(&wferr);
        wcin.tie(&wcout);
        wcerr.tie(&wcout);
        wcerr.setf(ios_base::unitbuf);
        wclog.tie(&wcout);
        wfin.pubsetbuf(0, 0);
        wfout.pubsetbuf(0, 0);
        wferr.pubsetbuf(0, 0);
    }
}

__wInit::~__wInit()
{
    if (--winit_cnt_s == 0)
    {
        wcout.flush();
        wcerr.flush();
        wclog.flush();
#ifdef __MWERKS__
        __destroy(&wcin);
        __destroy(&wcout);
        __destroy(&wcerr);
        __destroy(&wclog);
#endif
    }
}

ios_base::Init::Init()
{
    static __nInit n;
    static __wInit w;
}

}
