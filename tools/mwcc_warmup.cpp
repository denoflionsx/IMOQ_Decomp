// Compiled first, in the same mwccps2 run as every game file (see the mwcc rule
// in configure.py); its object is thrown away.
//
// mwccps2 3.0.1 never clears the argument-register masks of its runtime-helper
// calls (fptodp, dpadd, ...): every helper call "uses" every argument register
// an earlier helper call in the same compiler process used. The game was built
// many files per compiler run, so by the time a file was compiled, earlier files
// had done double arithmetic and left $a0/$a1 in the mask. One double add here
// recreates that state. It changes only EigenVector (system/sysaxis.cpp).
// Found by the compiler decomp (MQCompiler_Decomp, answers.md 1a).
double mwcc_warmup(double a, double b)
{
    return a + b;
}
