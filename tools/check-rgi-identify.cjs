'use strict';
// Run the actual Identify hook body against controlled host dependencies.
const fs=require('node:fs'),path=require('node:path'),cp=require('node:child_process');
const root=path.resolve(__dirname,'..');
const [compiler,outDirArg,sourceArg]=process.argv.slice(2);
if(!compiler||!outDirArg)throw Error('Usage: node tools/check-rgi-identify.cjs COMPILER OUTPUT_DIRECTORY [IPOD_HOOK_SOURCE]');
const out=path.resolve(outDirArg),src=sourceArg?path.resolve(sourceArg):path.join(root,'native/delphi-qnx/src/ipod_hook.c');
const source=fs.readFileSync(src,'utf8'),start=source.indexOf('static int add_route_component('),open=source.indexOf('{',start);let depth=1,i=open+1;
for(;depth&&i<source.length;i++){if(source[i]==='{')depth++;else if(source[i]==='}')depth--;}
if(start<0||open<0||depth)throw Error('Identify function not found');
fs.mkdirSync(out,{recursive:true});const generated=path.join(out,'identify-readiness.c'),exe=path.join(out,process.platform==='win32'?'identify-readiness.exe':'identify-readiness');
fs.writeFileSync(generated,fs.readFileSync(path.join(root,'test/offline-rgi/identify-readiness.template.c'),'utf8').replace('/* PRODUCTION_FUNCTION */',source.slice(start,i)));
const rgi=path.join(root,'native/rgi');const build=cp.spawnSync(compiler,['-I'+path.join(rgi,'include'),'-o',exe,generated,path.join(rgi,'src/dcc_identify.c'),path.join(rgi,'src/dcc_rgi.c')],{encoding:'utf8'});
if(build.error)throw build.error;if(build.status!==0){process.stderr.write(build.stdout+build.stderr);process.exit(build.status||1);}
const run=cp.spawnSync(exe,[],{encoding:'utf8'});if(run.error)throw run.error;process.stdout.write(run.stdout);process.stderr.write(run.stderr);process.exitCode=run.status||0;
