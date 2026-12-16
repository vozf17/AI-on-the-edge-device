// Run from repository root with Node.js, no dependencies.
const fs = require('node:fs');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const root = 'sd-card/html/';
const context = vm.createContext({ console });
for (const script of ['readconfigcommon.js', 'readconfigparam.js']) {
    vm.runInContext(fs.readFileSync(root + script, 'utf8'), context);
}
// Exercise the real configuration reader and serializer (not mocks).
const input = fs.readFileSync('sd-card/config/config.ini', 'utf8')
    .replace(/^SynchronizeToClock\s*=.*\r?\n/gm, '')
    .replace(/^TimeOffsetSeconds\s*=.*\r?\n/gm, '');
context.config_gesamt = input;
vm.runInContext('ParseConfig()', context);
let p = context.param.AutoTimer;
assert.equal(p.SynchronizeToClock.value1, 'false');
assert.equal(p.TimeOffsetSeconds.value1, '0');
assert.equal(p.SynchronizeToClock.enabled, true);
assert.equal(p.TimeOffsetSeconds.enabled, true);
const previousNumbers = JSON.stringify(context.NUMBERS);
p.SynchronizeToClock.value1 = 'true';
p.TimeOffsetSeconds.value1 = '10';
vm.runInContext('WriteConfigININew()', context);
const output = context.config_split.join('\n');
assert.match(output, /^SynchronizeToClock = true$/m);
assert.match(output, /^TimeOffsetSeconds = 10$/m);
assert.match(output, /^Interval = 5$/m);
assert.equal(JSON.stringify(context.NUMBERS), previousNumbers);
context.config_gesamt = output;
context.NUMBERS = [];
context.REFERENCES = [];
vm.runInContext('ParseConfig()', context);
p = context.param.AutoTimer;
assert.equal(p.SynchronizeToClock.value1, 'true');
assert.equal(p.TimeOffsetSeconds.value1, '10');
const html = fs.readFileSync(root + 'edit_config_template.html', 'utf8');
for (const key of ['SynchronizeToClock', 'TimeOffsetSeconds']) {
    assert.match(html, new RegExp(`id="AutoTimer_${key}_value1"`));
    assert.ok(html.includes(`WriteParameter(param, category, "AutoTimer", "${key}", false)`));
    assert.ok(html.includes(`ReadParameter(param, "AutoTimer", "${key}", false)`));
}
console.log('Clock configuration: old-config defaults, serialization and reparse passed');
