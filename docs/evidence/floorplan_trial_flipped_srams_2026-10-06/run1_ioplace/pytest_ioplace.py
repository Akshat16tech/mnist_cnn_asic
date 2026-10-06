import sys, antlr4, ioplace_parser
r = ioplace_parser.parse(open(sys.argv[-1]).read())
print('IMPORT_OK antlr4 from %s; sides %s' % (antlr4.__file__, {k: v.pins for k, v in r.items()}))
