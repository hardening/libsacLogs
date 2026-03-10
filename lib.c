#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned int uint;
typedef uint32_t undefined4;
typedef uint8_t undefined1;
typedef uint64_t undefined8;

static void initLib(void) __attribute__((constructor));

static FILE *outputFile = NULL;

void initLib(void)
{
	const char *outputFileStr = getenv("SAC_LOGS");
	if (outputFileStr) {
		FILE *outF = fopen(outputFileStr, "a");
		if (outF)
			outputFile = outF;
	} else {
		outputFile = stdout;
	}
}



long etLogEnterFunction_Prepare(undefined8 level,undefined8 param_2,undefined1 param_3)
{
	fprintf(outputFile, "etLogEnterFunction_Prepare(%ld)\n", level);
	return 0;
}

typedef struct {
	char name[200];
	bool inHeaders;
} FunctionCall;

#define NSTACK_SIZE 30
static int currentFunctionDepth = 0;
static FunctionCall callstack[NSTACK_SIZE] = { 0 };

static void doIndent(int n) {
	fprintf(outputFile, "D:");
	for (int i = 0; i < n; i++)
		fprintf(outputFile, "    ");
}

undefined8 etLogEnterFunction_PrepareEx(int level, const char *category, const char *funct, undefined1 param_4)
{
	//printf("etLogEnterFunction_PrepareEx(level=%d,param_2=%s,param_3=%s)\n", level, param_2, param_3);
	FunctionCall *f = &callstack[currentFunctionDepth];
	if (f->inHeaders)
		fprintf(outputFile, ")\n");

	currentFunctionDepth++;
	f = &callstack[currentFunctionDepth];
	f->inHeaders = true;
	strncpy(f->name, funct, sizeof(f->name));
	doIndent(currentFunctionDepth-1);
	fprintf(outputFile, "%s(param_4=%d ", funct, param_4);

	return 4;
}
void etLogEnterFunction_Execute(uint level)
{
	//printf("etLogEnterFunction_Execute(%d)\n", level);
	FunctionCall *f = &callstack[currentFunctionDepth];
	f->inHeaders = false;
	fprintf(outputFile, ")\n");
}


int etLogLeaveFunction_Execute(uint level, int param_2)
{
	//printf("etLogLeaveFunction_Execute(level=%d,param_2=%d\n", level, param_2);
	FunctionCall *f = &callstack[currentFunctionDepth];
	doIndent(currentFunctionDepth-1);
	fprintf(outputFile, ">%s()=%d\n", f->name, param_2);
	currentFunctionDepth--;

	return 0;
}

undefined8 etLogLeaveFunction_Prepare(void)
{
	return 0;
}

undefined4 etLogLevel(void)
{
	return 10;
}

undefined4 etLogEnable(undefined8 level, undefined4 enabled)
{
	fprintf(outputFile, "etLogEnable(level=%ld,enabled=%d)\n", level, enabled);
	return 0;
}

undefined8 etLogNumber(long level, char *name, uint param_3, uint param_4)
{
	const FunctionCall *f = &callstack[currentFunctionDepth];
	if (!f->inHeaders) {
		doIndent(currentFunctionDepth);
		fprintf(outputFile, "-");
	}
	fprintf(outputFile, "%s=0x%x ", name, param_4);
	if (!f->inHeaders)
		fprintf(outputFile, "\n");
	//printf("etLogNumber(level=%ld,%s,param_3=%d,param_4=%d)\n", level, name, param_3, param_4);
	return 0;
}

undefined8 etLogNumber64(long param_1,undefined8 param_2,uint param_3,long param_4)
{
	return 0;
}

void etLogOutput_Execute(long level, const char *func)
{
	fprintf(outputFile, "etLogOutput_Execute(level=%ld,%s)\n", level, func);
}

void etLogOutput_Prepare(void)
{
}

bool etLogOutput_PrepareEx(int level)
{
	fprintf(outputFile, "etLogOutput_PrepareEx(level=%d)\n", level);
	return true;
}


undefined8 etLogStruct(long level,char *name, void *cb, void *ptr, undefined4 len) {
	const FunctionCall *f = &callstack[currentFunctionDepth];

	if (!f->inHeaders) {
		doIndent(currentFunctionDepth);
		fprintf(outputFile, "-");
	}

	fprintf(outputFile, "%s=struct(%p len=%d) ", name, ptr, len);

	if (!f->inHeaders)
		fprintf(outputFile, "\n");
	return 0;
}



long etLogBuffer(long level, const char *name, uint param_3, uint8_t *buf, int buf_len)
{
	const FunctionCall *f = &callstack[currentFunctionDepth];

	if (!f->inHeaders){
		doIndent(currentFunctionDepth);
		fprintf(outputFile, "-");
	}

	if (param_3 == 8 && buf_len < 2000) {
		char buffer[2000];
		memcpy(buffer, buf, buf_len);
		buffer[buf_len] = 0;
		fprintf(outputFile, "%s='%s' ", name, buffer);
	} else {
		fprintf(outputFile, "%s=", name);
		if (buf) {
			fprintf(outputFile, "(");
			for(int i = 0; i < buf_len; i++) {
				fprintf(outputFile, "%.2x", buf[i]);
				if (i < buf_len-1)
					fprintf(outputFile, " ");
			}
			fprintf(outputFile, ") ");
		} else
			fprintf(outputFile, "buffer(param3=0x%x,buf=%p,len=%d) ", param_3, buf, buf_len);
	}
	if (!f->inHeaders)
		fprintf(outputFile, "\n");
	return 0;
}
