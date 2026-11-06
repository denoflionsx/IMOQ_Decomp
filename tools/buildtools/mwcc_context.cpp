// Reproduce persistent runtime-helper argument masks in stock MWCC 3.0.1.
// See docs/decompilation.md. This context is empirical;
// the original compiler invocation is unknown. The context object is not linked.

double mwcc_warmup(double a, double b)
{
    return a + b;
}
