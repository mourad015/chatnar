export const meta = {
  name: 'reel-qa',
  description: 'Independent QA of one finished horror reel: pictures, captions/story, sound/sync, then a skeptical check of every finding',
  phases: [{ title: 'Review' }, { title: 'Verify' }],
}
const A = args
const F = { type: 'object', required: ['findings', 'checked'], properties: {
  checked: { type: 'string', description: 'what was actually looked at / measured, with numbers' },
  findings: { type: 'array', items: { type: 'object', required: ['time', 'severity', 'problem', 'evidence', 'fix'], properties: {
    time: { type: 'string', description: 'seconds in the video, start-end' },
    severity: { type: 'string', enum: ['blocker', 'major', 'minor'] },
    problem: { type: 'string' }, evidence: { type: 'string', description: 'frame file or measured number' }, fix: { type: 'string' } } } } } }
const V = { type: 'object', required: ['verdicts'], properties: { verdicts: { type: 'array', items: { type: 'object', required: ['index', 'real', 'worthFixing', 'why'], properties: {
  index: { type: 'integer' }, real: { type: 'boolean' }, worthFixing: { type: 'boolean' }, why: { type: 'string' } } } } } }
const ctx = `You are an independent reviewer of a finished vertical Instagram Reel (1080x1920, 30fps, ${A.dur}s), a Tunisian Derja horror story told to "you" (female) by a female narrator. It is drawn in code in a flat illustrated style.
Video: "${A.dir}/renders/final/${A.name} ${A.ver} - 1080p.mp4" (a 720p twin sits beside it; use the 720p for extracting frames, it is faster).
Script text: ${A.dir}/plan/script.txt (recorded wording: plan/script_recorded.txt). Word timings: ${A.dir}/plan/beats.json / beats_t.json. Cue list: ${A.dir}/audio/cues.json. Mix parts: ${A.dir}/renders/audio/.
Story summary: ${A.story}
Series rules: no headline text in the hook, only the spoken captions (red in the hook, white/amber later is intended). Every story has a "بلاش" (free) offer. It ends on a comment vote with cards at the top, then a black title card with "الجزء الأول" and the follow line. Characters have one design each. "You" is a girl with long dark hair and pink top. Blurry caption words are words animating in (intended). Soft round bokeh dots, film grain and vignette are intended. Transitions (wipe, flash, whip, dip to black) are intended when brief. The dark soft patch behind captions is intended.
Constraints: READ-ONLY on the project, do not edit or delete project files. Put any extracted files in a NEW folder ${A.tmp}/<your-role>/ . A render is running on this 4-core machine: use ffmpeg with -threads 1, one job at a time, keep each command under a minute. Send nothing outside this machine. Report only problems a viewer or the owner would notice; be specific with the time in seconds. An empty list is a good answer if it is clean. Look at images with the Read tool, at a size where details are visible.`
const h = A.dur / 2
const pic = (a, b) => `${ctx}
ROLE: picture review of seconds ${a}-${b}. Extract frames at 3 per second over that range, scaled to 360 px wide, tiled 6x3 with the time burnt in or computed from position, and look at EVERY sheet. Then open full-size frames for anything doubtful, plus one full-size frame of each distinct shot. Look for: broken or odd anatomy (hands, faces, necks), objects cut or floating, edges of the set where the drawing stops, holes or untextured areas, wrong perspective, glitches of one or two frames at cuts, a character changing look between shots, a shot too dark to read, a picture that contradicts the words spoken at that moment, on-screen writing that is misspelt or clipped, shots held too long without movement (over about 3 s).`
const REV = [
  { key: 'pictures-1', prompt: pic(0, h.toFixed(1)) },
  { key: 'pictures-2', prompt: pic(h.toFixed(1), A.dur) },
  { key: 'captions-story', prompt: `${ctx}
ROLE: captions, writing and story. Check against the recorded script: every spoken line has its caption, right words, right order, natural Tunisian Derja spelling, correct right-to-left punctuation, nothing cut at the frame edge, captions no wider than about 840 px and clear of the right 120 px strip where Instagram buttons sit, not covering a speaker's eyes or clashing with writing in the picture, readable contrast. Speaker tags correct for who is talking. Vote cards: text matches the three choices as spoken, right card lit at the right time, all readable. End card text correct. Also judge story clarity for a first-time viewer, whether the hook (first 3 s) is clear and strong, and whether links to older episodes are understandable. Extract frames at the middle and end of each caption phrase using the timing file.` },
  { key: 'sound-sync', prompt: `${ctx}
ROLE: sound and technical, by measurement (you cannot listen; say so). Measure on the delivered 1080p file: integrated loudness (target about -14 LUFS), true peak (≤ -1 dBTP), silent gaps over 0.7 s, clicks or clipping, abrupt level jumps, abrupt ending. Music vs voice level (target 17-18 LU under), effects vs voice on the spoken words (an effect must not mask a word; compare 300-4000 Hz energy of the effects part with the voice while words are spoken). Verify that word timings match real speech onsets: compute a speech envelope from the voice track and compare with each caption word's start, list words off by more than 0.2 s. If whisper or another recognizer is already installed locally, use it as a second check, do not download large models. Check A/V stream lengths match, constant frame rate, frame count = floor(${A.dur}*30), black or frozen frames, that the four rendered segments join with no repeated or missing frames (joins at each quarter of the frame count), file codec/profile fit for Instagram, and 720p twin equal in content.` },
]
const out = await pipeline(REV,
  r => agent(r.prompt, { label: `review:${r.key}`, phase: 'Review', schema: F }),
  (res, r) => {
    if (!res) return { key: r.key, error: 'reviewer returned nothing' }
    if (!res.findings.length) return { key: r.key, checked: res.checked, findings: [] }
    return agent(`${ctx}
ROLE: skeptical verifier. Another reviewer reported these problems. For each one, extract the frames or redo the measurement yourself and try to prove it WRONG. real=true only if you see or measure it yourself. worthFixing=true only if an ordinary viewer on a phone would notice or the owner would be embarrassed by it. Use index as given. Work in ${A.tmp}/verify-${r.key}/.
${JSON.stringify(res.findings.map((f, index) => ({ index, ...f })), null, 1)}`, { label: `verify:${r.key}`, phase: 'Verify', schema: V })
      .then(v => ({ key: r.key, checked: res.checked, findings: res.findings.map((f, i) => ({ ...f, verdict: v?.verdicts.find(x => x.index === i) ?? 'unverified' })) }),
        e => ({ key: r.key, checked: res.checked, findings: res.findings, error: e.message }))
  })
return out