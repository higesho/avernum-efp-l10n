"""Prepare jobs for a new language with the same chunk groups as the Korean jobs.

usage:
    L10N_LANG=de python -I prep_jobs_like.py TRANS_DIR JOB [JOB ...]

Reads TRANS_DIR/jobs/<JOB>.json (the Korean job: its chunk list) and writes
TRANS_DIR/jobs_<lang>/<JOB>.json through prep_job.py (glossary, voices, known of this language).
"""
import json
import os
import subprocess
import sys

tdir, jobs = sys.argv[1], sys.argv[2:]
for j in jobs:
    chunks = json.load(open(os.path.join(tdir, 'jobs', j + '.json'), encoding='utf-8'))['chunks']
    subprocess.run([sys.executable, '-I', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'prep_job.py'),
                    tdir, j] + chunks, check=True)
